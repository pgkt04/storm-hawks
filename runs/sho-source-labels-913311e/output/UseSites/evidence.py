"""Static W39 evidence limited to the pinned script references and Entity.base."""
import argparse
from collections import Counter, defaultdict
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path


def pinned(path, digest):
    data = path.read_bytes()
    if sha256(data).hexdigest() != digest:
        raise ValueError(f'{path}: SHA-256 mismatch')
    return data


def rows(path, digest):
    header, *body = pinned(path, digest).decode('ascii').splitlines()
    fields = header.split('\t')
    return {i: dict(zip(fields, line.split('\t'), strict=True)) for i, line in enumerate(body, 2)}


def locate(root, addresses):
    funcs = root / 'runs/sho-script-owners-913311e/export/functions.tsv'
    table = pinned(funcs, '42998fd3f741f6bf46bfbaa357699abaa569f3b851b399992d660914f93b9226')
    entries = {}
    for n, raw in enumerate(BytesIO(table)):
        if n:
            addr, _, thunk, _ = raw.split(b'\t', 3)
            va = int(addr, 16)
            if va in addresses:
                entries[va] = ('thunk' if thunk == b'1' else 'entry', n + 1)
    gen = root / 'runs/sho-thread-values-913311e/generated'
    files = json.loads(pinned(gen / 'generated.json', 'ccfcca3df89eb47d31988ef31caf30e96353e8c1520ed5917278ec50c1dd2899'))['files']
    wanted = {hex(va).encode(): va for va in addresses}
    bands = defaultdict(dict)
    evidence = {}
    for raw in BytesIO(pinned(gen / 'sites.tsv', files['sites.tsv'])):
        token = raw[:raw.index(b'\t')]
        if token not in wanted:
            continue
        addr = wanted[token]
        owner = raw.split(b'\t', 4)[3]
        if addr in evidence or owner != (token if addr in entries else b''):
            raise ValueError(f'{addr:#x}: repeated site or W22/W37 ownership disagreement')
        evidence[addr] = entries.get(addr, ('unowned', ''))
        bands[f'bands/{addr & ~65535:08x}.cpp'][b'case ' + token + b':\n'] = addr
    cases = {}
    for path, expected in bands.items():
        section = ''
        for n, text in enumerate(BytesIO(pinned(gen / path, files[path])), 1):
            if text.startswith(b'Transfer '):
                section = text[9:].partition(b'(')[0].decode('ascii')
            if text in expected:
                addr = expected[text]
                if addr in cases or not section:
                    raise ValueError(f'{addr:#x}: duplicate case or missing section')
                cases[addr] = (*evidence[addr], f'{path}:{n}', section)
    if cases.keys() != addresses:
        raise ValueError('not all selected numeric code targets have exact W37 cases')
    return cases


def report(root, refs):
    w1 = root / 'runs/sho-wave1-913311e/output'
    source = rows(w1/'ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627')
    links = rows(refs, '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73')
    members = rows(w1/'EngineTypes/members.tsv', 'c134e036694a55250ebd0e2582e4d8107243906cba8330958d5f970829da8397')
    (member,) = [(i, r) for i, r in members.items() if (r['map_anchor'], r['name']) == ('Entity', 'base')]
    mline, attr = member
    if attr['setter_evidence'] != 'read_only_diagnostic':
        raise ValueError('expected diagnostic member role')
    groups = defaultdict(list)
    for line, site in source.items():
        export = links[line]['export_line']
        name = site['module'] + '.' + site['member']
        groups[export, name, site['extended_kind'], site['extended_target_va']].append(line)
        if site['tp_new']:
            groups[export, name, 'tp_new', site['tp_new']].append(line)
    for field, role in [('getter', 'getter'), ('setter', 'setter_diagnostic')]:
        groups[f'members:{mline}', 'Entity.base', role, hex(int(attr[field + '_va'], 16))] = []
    addresses = {int(va, 16) for _, _, role, va in groups if role not in ('type', 'unknown')}
    cases = locate(root, addresses)
    print('export_line_or_member\tname\trole\ttarget\tstatus\tW22_entry_line\tW37_case\tsection\tuses\tsource_lines')
    counts = Counter()
    for (export, name, role, va), lines in groups.items():
        if role in ('type', 'unknown'):
            location = ('data' if role == 'type' else 'unknown', '', '', '')
        else:
            location = cases[int(va, 16)]
        if lines:
            counts[role, location[0]] += len(lines)
        print(export, name, role, va, *location, len(lines), ','.join(map(str, lines)), sep='\t')
    for (role, status), n in sorted(counts.items()):
        print(f'# {role} {status}: {n}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', type=Path, default=Path('.'))
    parser.add_argument('--refs', type=Path, default=Path(__file__).with_name('refs.tsv'))
    args = parser.parse_args()
    report(args.root, args.refs)
