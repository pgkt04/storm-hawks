"""Literal, static reference projection. Never load packaged code."""
import argparse
import collections
import hashlib
import io
import json
from pathlib import Path

BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
DOMAINS = ('active', 'methods', 'helpers', 'mixed')
HEADER = b'domain\tpc\tkind\ttarget\tordinal\n'
SITE = 'va size ops owner mnemonic kind target reason'
OUT = Path(__file__).resolve().parent


def check(ok, detail):
    if not ok:
        raise ValueError(detail)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def pinned(p, expected):
    b = p.read_bytes()
    check(sha(b) == expected, ('digest', p))
    return b


def rows(data, fields):
    src = io.StringIO(data.decode('ascii'))
    header = fields.split()
    check(src.readline() == '\t'.join(header) + '\n', fields)
    for i, line in enumerate(src, 2):
        parts = line[:-1].split('\t')
        if len(parts) != len(header) or not line.endswith('\n') or '\r' in line:
            raise ValueError((fields, i))
        yield parts


def addr(s):
    n = int(s, 16)
    check(s == hex(n) and 0 <= n <= 0xffffffff, s)
    return n


def table_map(domain, b):
    active = domain == 'active'
    field = 'owner' if active else 'entry'
    result = {}
    for pc, owner, cmp_, ja, default, reg, table, arms in rows(b, f'pc {field} cmp ja default reg table targets'):
        n = addr(pc)
        targets = tuple(map(addr, arms.split(',')))
        check(n not in result and targets and addr(cmp_) < addr(ja) < n, pc)
        result[n] = (addr(owner), targets, addr(default), addr(ja))
    return result


def project(domain, sites, tables):
    """Sorted sites consumed once. Only explicit target cells and table literals."""
    seen = set()
    previous = -1
    for pc, kind, target, reason, owner, mnemonic in sites:
        check(pc > previous, ('site order', domain, pc))
        previous = pc
        if target:
            yield pc, kind, addr(target), '', reason
        if pc in tables:
            entry, arms, default, ja = tables[pc]
            held = domain == 'mixed'
            check(not target and mnemonic == 'JMP', pc)
            if held:
                check(kind == 'stop' and reason == 'indirect-or-local-branch' and not owner, pc)
            else:
                check(domain == 'active' and kind == 'switch' and owner == hex(entry), pc)
            seen.add(pc)
            label = 'held-table' if held else 'switch'
            for i, t in enumerate(arms):
                yield pc, label, t, str(i), reason
            yield pc, label, default, 'default', reason
        else:
            check(kind != 'switch', ('missing table', pc))
    check(seen == tables.keys(), ('unmatched table', tables.keys() - seen))


def line(domain, pc, kind, target, ordinal):
    return f'{domain}\t{pc:#x}\t{kind}\t{target:#x}\t{ordinal}\n'.encode('ascii')


def compare(expected, actual):
    if expected != actual:
        a, b = io.BytesIO(expected), io.BytesIO(actual)
        i = 1
        while True:
            x, y = a.readline(), b.readline()
            if x != y:
                raise ValueError(('literal mismatch', i, x, y))
            i += 1


def controls():
    # Independent synthetic records: source aliases, duplicate literals, omitted
    # empty targets, a direct self-reference and a repeated default.
    fake = [(1, 'stop', '0x1', 'held', '', 'CALL'), (2, 'ret', '', '', '', 'RET'),
            (3, 'stop', '', 'indirect-or-local-branch', '', 'JMP')]
    tab = {3: (1, (8, 5, 8), 8, 2)}
    def render(s, t):
        return HEADER + b''.join(line('mixed', *x[:4]) for x in project('mixed', s, t))
    golden = (HEADER + b'mixed\t0x1\tstop\t0x1\t\n' + b'mixed\t0x3\theld-table\t0x8\t0\n'
              b'mixed\t0x3\theld-table\t0x5\t1\nmixed\t0x3\theld-table\t0x8\t2\n'
              b'mixed\t0x3\theld-table\t0x8\tdefault\n')
    compare(golden, render(fake, tab))
    bad = {'deduplicated': render(fake, {3: (1, (8, 5), 8, 2)}),
           'sorted': render(fake, {3: (1, (5, 8, 8), 8, 2)}),
           'fake_ret': golden + b'mixed\t0x2\tret\t0x3\t\n', 'drop_self': render(fake[1:], tab),
           'activated': golden.replace(b'stop', b'call'), 'default_number': golden.replace(b'default', b'3'),
           'wrong_domain': golden.replace(b'mixed', b'methods'), 'crlf': golden.replace(b'\n', b'\r\n'),
           'no_final_lf': golden[:-1], 'leading_zero': golden.replace(b'0x1', b'0x01')}
    for key, x in bad.items():
        try:
            compare(golden, x)
        except ValueError:
            continue
        raise ValueError(key)
    for s in (fake[::-1], fake[:-1], fake + fake[-1:]):
        try:
            render(s, tab)
        except ValueError:
            continue
        raise ValueError('bad source accepted')
    return list(bad) + ['site_order', 'missing_table_site', 'duplicate_site']


def derive(base, trial):
    cat = json.loads(pinned(base / 'catalog.json', BASE))
    files = cat['files']
    def fetch(rel):
        return pinned(base / rel, files[rel])
    ix = json.loads(pinned(trial / 'index.json', TRIAL))
    check(ix['catalog'] == BASE and ix['targets'] == files['targets.tsv'] and ix['authorized'] is False, 'trial')
    named = {addr(r[0]): r[1] for r in rows(fetch('targets.tsv'), 'target status owner active methods helpers mixed')}
    roots = {k for k,v in named.items() if v == 'unowned'}
    check(roots == set(map(addr, ix['ranges'])) and len(roots) == 653, 'unowned')
    packets = {}
    for raw in pinned(trial / 'packets.jsonl', ix['packets']).splitlines():
        (pc, size, mnemonic, ops), _, _ = json.loads(raw)
        packets[pc] = (size, mnemonic, len(ops))
    check(len(packets) == ix['rows'], 'packets')
    fragments = sorted((a,b,addr(entry)) for entry, ranges in ix['ranges'].items() for a,b in ranges)
    owners = {}
    prev_end = 0
    for a,b,entry in fragments:
        check(prev_end <= a < b, (a,b))
        while a < b:
            owners[a] = entry
            a += packets[a][0]
        check(a == b, b)
        prev_end = b
    check(owners.keys() == packets.keys(), 'incomplete fragments')
    bands = sorted(k for k in files if k.startswith('bands/'))
    low, high = int(Path(bands[0]).stem,16), int(Path(bands[-1]).stem,16) + 65536
    # Exact start flags only. Interiors and absent starts never acquire labels.
    mask = bytearray(high - low)
    def classify(n):
        flag = mask[n-low] if low <= n < high else 0
        primary = ('orphan' if n in owners else 'unowned') if flag & 2 else 'owned'
        if flag < 4:
            return primary if flag else 'absent'
        types = [primary] if flag & 3 else []
        types.extend(d for i,d in enumerate(DOMAINS[1:],2) if flag & (1 << i))
        return '+'.join(types)
    counts = collections.defaultdict(collections.Counter)
    evidence = {'controls': controls()}
    def add(group, *parts):
        counts[group]['/'.join(parts)] += 1
    def sites(domain, names, bit):
        prev = low
        active = domain == 'active'
        for name in names:
            band = int(Path(name).stem,16) if active else None
            for r in rows(fetch(name), SITE + (' line' if active else '')):
                pc, size = addr(r[0]), int(r[1])
                owner, mnemonic, kind, target, reason = r[3:8]
                if not (prev <= pc < pc + size <= high) or (active and pc & ~65535 != band):
                    raise ValueError((name, pc, prev))
                prev = pc + size
                i = pc - low
                if active:
                    mask[i] = 1 if owner else 2
                    if pc in owners:
                        check(not owner and packets.pop(pc) == (size, mnemonic, int(r[2])), pc)
                        add('orphan_sites', kind, mnemonic if kind == 'stop' else '-')
                else:
                    check(not owner and pc not in owners, (domain, pc))
                    mask[i] |= bit
                add('site_cells', domain, kind, 'literal' if target else 'empty')
                yield pc, kind, target, reason, owner, mnemonic
    buf = io.BytesIO()
    buf.write(HEADER)
    literals = {}
    for i, domain in enumerate(DOMAINS):
        sources = bands if i == 0 else [domain + '/sites.tsv']
        tables = table_map(domain, fetch('switches.tsv' if not i else 'mixed/tables.tsv')) if i in (0,3) else {}
        check(len(tables) == (2,0,0,4)[i], domain)
        table_ja = {ja: default for _,_,default,ja in tables.values()}
        for pc, kind, target, ordinal, reason in project(domain, sites(domain, sources, 1 << (i+1)), tables):
            buf.write(line(domain, pc, kind, target, ordinal))
            add('contacts', domain, kind)
            if pc == target:
                add('self', domain, kind)
            if kind == 'stop':
                add('withheld', domain, reason)
            if ordinal:
                add('table_literals', domain, hex(pc), 'default' if ordinal == 'default' else 'arm')
            if pc in table_ja:
                check(kind == 'branch' and target == table_ja.pop(pc), pc)
            if i:
                literals.setdefault((pc, kind, target, ordinal), []).append(domain)
        check(not table_ja, table_ja)
    check(not packets, 'missing signed sites')
    # Detached contacts are small. Match the active stream against them by
    # literal coordinates, keeping different domains at a shared PC separate.
    for pc in named:
        add('named_starts', named[pc], classify(pc))
    for flag,n in collections.Counter(mask).items():
        if flag:
            counts['physical_starts'][str(flag)] = n
    incoming = collections.defaultdict(collections.Counter)
    touched = set()
    examples = {}
    payload = buf.getvalue()
    for domain, pc_hex, kind, t_hex, ordinal in rows(payload,'domain pc kind target ordinal'):
        pc, t = addr(pc_hex), addr(t_hex)
        source = classify(pc).split('+',1)[0] if domain == 'active' else domain
        if domain == 'active' and (pc, kind, t, ordinal) in literals:
            literals[pc, kind, t, ordinal].insert(0, domain)
        dest = classify(t)
        add('projection', source, kind, dest)
        if t in named:
            incoming[t][domain] += 1
            add('exact_named', domain, kind, named[t])
        if t in owners:
            touched.add(owners[t])
            add('orphan_destination', source, kind, 'entry' if t in roots else 'nonentry',
                'same' if owners.get(pc) == owners[t] else 'other')
        if pc in owners and kind in ('call','service','switch'):
            raise ValueError(('unexpected orphan permission', pc))
        key = '/'.join((source,kind,dest,named.get(t,'-')))
        examples.setdefault(key, [domain,pc_hex,kind,t_hex,ordinal])
    for v in literals.values():
        if len(v) > 1:
            add('shared_literal', *v)
    named_lines = ['target\tstatus\t' + '\t'.join(DOMAINS) + '\n']
    for t,status in sorted(named.items()):
        hits = incoming.get(t, {})
        add('named_coverage',status,'hit' if hits else 'none')
        named_lines.append(f'{t:#x}\t{status}\t' + '\t'.join(str(hits.get(d,0)) for d in DOMAINS) + '\n')
    evidence.update(counts)
    evidence.update(examples=examples, orphan_extents_touched=len(touched), sha256=sha(payload),
                    length=len(payload), records=payload.count(b'\n')-1)
    return payload, ''.join(named_lines).encode('ascii'), evidence, files


def main():
    p = argparse.ArgumentParser()
    for k in ('root','baseline','baseline-sha','trial','trial-sha','post','post-sha'):
        p.add_argument('--'+k, required=not k.startswith('post'))
    a = p.parse_args()
    check(a.baseline_sha == BASE and a.trial_sha == TRIAL, 'pins')
    check(bool(a.post) == bool(a.post_sha), 'post pair')
    root = Path(a.root)
    data, names, summary, files = derive(root/a.baseline/'review', root/a.trial)
    if a.post:
        post = root/a.post/'review'
        cat = json.loads(pinned(post/'catalog.json', a.post_sha))
        for name, digest in files.items():
            if name.startswith('bands/') or name.endswith('/sites.tsv') or name in ('targets.tsv','switches.tsv','mixed/tables.tsv'):
                check(cat['files'][name] == digest and sha((post/name).read_bytes()) == digest, name)
        compare(data, pinned(post/'contacts.tsv', cat['files']['contacts.tsv']))
    else:
        (OUT/'contacts.tsv').write_bytes(data)
        (OUT/'named.tsv').write_bytes(names)
        (OUT/'summary.json').write_bytes((json.dumps(summary, indent=2, sort_keys=True)+'\n').encode('ascii'))
    print('OK', 'post' if a.post else 'baseline', summary['records'], summary['sha256'], summary['contacts'])


if __name__ == '__main__':
    main()
