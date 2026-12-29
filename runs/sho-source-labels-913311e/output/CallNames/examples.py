"""Selected W39 offline navigation witnesses, not a general owner classifier."""
import argparse
import hashlib
import json
from pathlib import Path


def checked(path, digest):
    raw = path.read_bytes()
    if hashlib.sha256(raw).hexdigest() != digest:
        raise ValueError(f'digest mismatch: {path}')
    return raw


def rows(raw):
    head, *lines = raw.decode('ascii').splitlines()
    return {n: dict(zip(head.split('\t'), row.split('\t'), strict=True)) for n, row in enumerate(lines, 2)}


def examples(root, refs):
    w1 = root / 'runs/sho-wave1-913311e/output'
    w22 = root / 'runs/sho-script-owners-913311e/export'
    w37 = root / 'runs/sho-thread-values-913311e/generated'
    sites = rows(checked(w1 / 'ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'))
    exports = rows(checked(w1 / 'BindingIndex/bindings_ext.tsv', 'bdc4b98f64add6a9cbf4ccb287a0309a85aceac83310b206a4c1555486b66bb8'))
    members = rows(checked(w1 / 'EngineTypes/members.tsv', 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397'))
    source_map = rows(checked(refs, '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'))
    functions = rows(checked(w22 / 'functions.tsv', '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226'))
    entries = {int(f['entry_va'], 16): (f, n) for n, f in functions.items()}
    files = json.loads(checked(w37 / 'generated.json', 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899'))['files']
    print('origin\tcontext\trole\tregistration_or_literal\ttarget\tW22_entry_line\tW37_case\tW37_dispatch_section')
    samples = []
    for n in (2, 45, 51, 76, 77, 78, 140, 193, 228, 229, 271, 301):
        s = sites[n]
        sr = source_map[n]
        if int(sr['source_line']) != n:
            raise ValueError(f'line map misaligned: {n}')
        ex = sr['export_line']
        origin = f'sites:{n}->exports:{ex}' if ex else f'sites:{n}->(none)'
        ctx = f"{s['qualified_scope']}:{s['line']} {s['candidate_phases']} {s['spelling']}"
        if ex:
            e = exports[int(ex)]
            samples.append((origin, ctx, e['kind'], e['registration_va'], e['target_va']))
            if e['tp_new']:
                samples.append((origin, ctx, 'tp_new', e['registration_va'], e['tp_new']))
        else:
            samples.append((origin, ctx, 'unknown', '', ''))
    m = members[144]
    if (m['map_anchor'], m['name'], m['setter_evidence']) != ('Entity', 'base', 'read_only_diagnostic'):
        raise ValueError('not the expected member')
    for field, role in [('getter', 'getter'), ('setter', 'setter_diagnostic')]:
        samples.append(('members:144', 'Entity.base (no sites row)', role, m[field + '_literal_va'], m[field + '_va']))

    # Match exact entry and case tokens only; this deliberately has no enclosing-PC fallback.
    found = {}
    for addr in {int(t, 16) for _, _, role, _, t in samples if role not in ('type', 'unknown')}:
        band = f'bands/{addr & ~0xffff:08x}.cpp'
        found.setdefault(band, {})[f'case 0x{addr:x}:'.encode()] = addr
    cases = {}
    for band, targets in found.items():
        section = ''
        for line, text in enumerate(checked(w37 / band, files[band]).splitlines(), 1):
            if text.startswith(b'Transfer '):
                section = text[len(b'Transfer '):].partition(b'(')[0].decode('ascii')
            if text in targets:
                addr = targets[text]
                if addr in cases:
                    raise ValueError(f'duplicate case 0x{addr:x}')
                cases[addr] = f'{band}:{line}', section
    for origin, ctx, role, witness, target in samples:
        entry, case, section = '', '', ''
        if role not in ('unknown', 'type'):
            addr = int(target, 16)
            if addr in entries:
                f, entry = entries[addr]
                if f['thunk'] != '0':
                    entry = f'{entry} (thunk)'
            else:
                entry = '(no exact W22 entry)'
            case, section = cases.get(addr, ('(no exact W37 case)', ''))
        print(origin, ctx, role, witness, target, entry, case, section, sep='\t')


if __name__ == '__main__':
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', type=Path, default=Path('.'))
    ap.add_argument('--refs', type=Path, default=Path(__file__).with_name('refs.tsv'))
    a = ap.parse_args()
    examples(a.root, a.refs)
