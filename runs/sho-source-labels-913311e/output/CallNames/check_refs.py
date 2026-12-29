"""W39 static source-line to binding-line join. W1 TSV data only."""
import argparse
import hashlib
import sys
from pathlib import Path

ROOT = Path('runs/sho-wave1-913311e/output')
SITES = ('ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627')
EXPORTS = ('BindingIndex/bindings_ext.tsv', 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8')
# These are literal observations in pinned sites.tsv, not rules for resolving imports.
ALIASES = {
    ('from', 'Vector3'): ('Math', 'Vector3'),
    ('from', 'Text'): ('GUI', 'Text'),
    ('from', 'ColourSequence'): ('Math', 'Vector4Animation'),
    ('reexport', 'BWMath.Matrix'): ('Math', 'Matrix'),
    ('reexport', 'BWMath.Vector3'): ('Math', 'Vector3'),
    ('reexport', 'BWMath.MatrixProduct'): ('Math', 'MatrixProduct'),
    ('dynamic_import', '__import__().player'): ('BigWorld', 'player'),
}


def load_table(root, spec):
    rel, expected = spec
    data = (root / ROOT / rel).read_bytes()
    digest = hashlib.sha256(data).hexdigest()
    if digest != expected:
        raise ValueError(f'{rel}: expected {expected}, got {digest}')
    header, *rows = data.decode('ascii').removesuffix('\n').split('\n')
    fields = header.split('\t')
    return (dict(zip(fields, line.split('\t'), strict=True)) for line in rows)


def join(sites, exports, aliases=ALIASES):
    by_name = {}
    for n, e in enumerate(exports, 2):
        key = (e['module'], e['member'])
        if key in by_name:
            raise ValueError(f'exports:{n}: ambiguous module/member {key}')
        by_name[key] = n, e
    result = bytearray(b'source_line\texport_line\n')
    for n, s in enumerate(sites, 2):
        key = s['module'], s['member']
        origin, spelling = s['origin'], s['spelling']
        if origin in ('W0', 'local_import'):
            matches = spelling == '.'.join(key)
        else:
            matches = aliases.get((origin, spelling)) == key
        if not matches:
            raise ValueError(f'sites:{n}: spelling/origin disagrees with {key}')
        site_fields = ('extended_kind', 'extended_target_va', 'tp_new', 'registration_va')
        actual = tuple(s[f] for f in site_fields)
        legacy = (s['W0_role'], s['W0_candidate_va'], s['W0_registrar_va'])
        if key not in by_name:
            if actual != ('unknown', '', '', '') or legacy != ('unknown', '', ''):
                raise ValueError(f'sites:{n}: missing export with positive evidence')
            target_line = ''
        else:
            target_line, e = by_name[key]
            expected = tuple(e[f] for f in ('kind', 'target_va', 'tp_new', 'registration_va'))
            if actual != expected:
                raise ValueError(f'sites:{n}: binding fields disagree with exports:{target_line}')
            expected_legacy = ((e['kind'], e['target_va'], e['registrar_va']) if e['in_wave0'] == '1'
                               else ('unknown', '', ''))
            if legacy != expected_legacy:
                raise ValueError(f'sites:{n}: W0 fields disagree with exports:{target_line}')
        result.extend(f'{n}\t{target_line}\n'.encode('ascii'))
    return bytes(result)


def self_test():
    e = dict(module='Example', member='Widget', kind='type', target_va='0x100', tp_new='0x200',
             registration_va='0x300', registrar_va='0x400', in_wave0='0')
    s = dict(module='Example', member='Widget', origin='W0', spelling='Example.Widget',
             extended_kind='type', extended_target_va='0x100', tp_new='0x200', registration_va='0x300',
             W0_role='unknown', W0_candidate_va='', W0_registrar_va='')
    u = dict(s, member='Wdiget', spelling='Example.Wdiget', extended_kind='unknown',
             extended_target_va='', tp_new='', registration_va='')
    a = dict(s, origin='from', spelling='Handle')
    aliases = {('from', 'Handle'): ('Example', 'Widget')}
    expected = b'source_line\texport_line\n2\t2\n3\t\n4\t2\n5\t2\n'
    if join([s, u, a, dict(s, qualified_scope='other', candidate_phases='alpha;omega')], [e], aliases) != expected:
        raise AssertionError('lost physical rows, alias, unknown, or repeated site')
    same_target = dict(e, module='Other', registration_va='0x310')
    other_site = dict(s, module='Other', spelling='Other.Widget', registration_va='0x310')
    if join([other_site, s], [e, same_target]) != b'source_line\texport_line\n2\t3\n3\t2\n':
        raise AssertionError('shared type target confused distinct registration keys')
    failures = [([s], [dict(e, in_wave0='1')]),
                ([s], [e, dict(e)]), ([dict(s, module='Other', spelling='Other.Widget')], [e]),
                ([dict(s, spelling='Example.WIDGET')], [e]), ([dict(a, spelling='handle')], [e]),
                ([dict(a, origin='reexport')], [e]), ([dict(u, registration_va='0x300')], [e]),
                ([dict(s, W0_role='type', W0_candidate_va='0x100', W0_registrar_va='0x300')], [e]),
                ([dict(s, extended_kind='unknown', extended_target_va='', tp_new='', registration_va='')], [e])]
    failures.extend(([dict(s, **{field: 'wrong'})], [e]) for field in
                    ('extended_kind', 'extended_target_va', 'tp_new', 'registration_va'))
    for sites, exports in failures:
        try:
            join(sites, exports, aliases)
        except ValueError:
            continue
        raise AssertionError('incorrect join accepted')
    print(f'synthetic exact join OK; {len(failures)} rejected inconsistencies')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path('.'))
    p.add_argument('--emit', type=Path, help='create a new refs.tsv; never overwrite')
    p.add_argument('--verify', type=Path, help='require byte-identical refs.tsv')
    p.add_argument('--self-test', action='store_true', help='only run invented-data cases')
    args = p.parse_args()
    if args.self_test:
        if args.emit or args.verify:
            p.error('--self-test does not write or verify files')
        self_test()
        return
    data = join(load_table(args.root, SITES), load_table(args.root, EXPORTS))
    if args.verify and args.verify.read_bytes() != data:
        raise ValueError(f'{args.verify}: not the exact ordered line map')
    if args.emit:
        with args.emit.open('xb') as out:
            out.write(data)
    print(f'{data.count(bytes([10])) - 1} sites; sha256={hashlib.sha256(data).hexdigest()}')


if __name__ == '__main__':
    try:
        main()
    except (ValueError, OSError) as exc:
        sys.exit(str(exc))
