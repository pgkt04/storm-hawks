"""Cross-compare the independently generated static reports; no peer code imports."""
from collections import Counter, defaultdict
from hashlib import sha256
import json
from pathlib import Path


def require(ok, name):
    if not ok:
        raise ValueError(name)


own = Path(__file__).parent
peer = own.parent / 'BodyTargets'
a = (own / 'kernels.tsv').read_bytes()
b = (peer / 'kernels.tsv').read_bytes()
require(a == b, 'kernel index bytes differ')
report = dict(kernel_index_bytes=len(a), kernel_index_sha256=sha256(a).hexdigest(),
              peer_only=len(set(b.splitlines()) - set(a.splitlines())),
              local_only=len(set(a.splitlines()) - set(b.splitlines())))
local = json.loads((own / 'proof.json').read_bytes())
other = json.loads((peer / 'pre.json').read_bytes())
bydomain = defaultdict(dict)
domains = defaultdict(list)
bodies = defaultdict(set)
arities = defaultdict(Counter)
for line in (own / 'contacts.tsv').read_text('ascii').splitlines()[1:]:
    domain, symbol, path, start, end, digest, arity, refs, _, calls, _, _ = line.split('\t')
    locations = [[int(s.partition(':')[0]) for s in group.split(',')] for group in refs.split(';')] if refs else []
    bydomain[domain][symbol] = (path, int(start), int(end), digest, locations)
    arities[domain][arity] += int(calls)
    domains[symbol].append(domain)
    bodies[symbol].add(digest)
report['overlaps'] = dict(detached_only={s: v for s, v in domains.items() if 'active' not in v},
                          different_body_bytes_for_same_spelling=sum(len(v) != 1 for v in bodies.values()),
                          distinct_spellings=len(domains), domain_sets=Counter('+'.join(v) for v in domains.values()),
                          shared_spellings=sum(len(v) > 1 for v in domains.values()))
require(report['overlaps'] == other['overlaps'], 'symbol overlaps')
base = Path('runs/sho-machine-fields-913311e/generated')
detached = {k: Path(f'runs/sho-{v}-913311e/sources') for k, v in
            [('methods', 'detached-methods'), ('helpers', 'motion-helpers'), ('mixed', 'mixed-tails')]}
cache = {}


def source(path):
    if path not in cache:
        if path.startswith('generated/bands/'):
            name = path.split('/')[-1]
            require(path == 'generated/bands/' + name and name.endswith('.cpp') and name[:8].isalnum()
                    and len(name) == 12, 'band path')
            file = base / 'bands' / name
        else:
            folder = path.split('/')[1]
            require(path == f'review/{folder}/review.cpp', 'detached path')
            file = detached[folder] / 'review.cpp'
        cache[path] = file.read_bytes().splitlines()
    return cache[path]


examples = Counter()
for dom, info in other['domains'].items():
    counts = local['domains'][dom]['counts']
    require(info['cases'] == counts['cases'] and info['definitions'] == counts['definitions']
            and info['operation_contacts'] == counts['contacts'], ('count', dom))
    require(arities[dom] == info['arity_histogram'], ('arity', dom))
    for shape, value in info['kinds'].items():
        name, form = shape.split('/')
        require(value == counts['inline:' + name if form == 'inline' else name], ('kind', dom, name))
    for item in info['examples'].values():
        va = item['va']
        lines = source(item['path'])
        i = item['case_line']
        # A stop's appended evidence comment is not part of the C++ statement.
        stmt = lines[i+1].partition(b' // ')[0].decode()
        require(lines[i-1] == f'case {va}:'.encode() and stmt == item['statement']
                and i+2 == item['statement_line'], ('case example', va))
        examples[dom] += 1
        k = item['kernel']
        if not k:
            require('op_' not in stmt, ('inline example', va))
            continue
        path, start, end, digest, refs = bydomain[dom][k['symbol']]
        require((path, start, end, digest) == (k['path'], k['line'], k['end'], k['source_sha256']), ('kernel', va))
        args = stmt.split(k['symbol'] + '(m,' + va)[1].split(')')[0].split(',')[1:]
        require(len(refs) == len(args) == len(k['operands']), ('nargs', va))
        for j, (arg, hits, op) in enumerate(zip(args, refs, k['operands'])):
            require(op == dict(formal=f'p{j}', literal=arg, references=sorted(set(hits))), ('refs', va, j))
        if k['branch_prefix_literals']:
            require(stmt.startswith('return branch(' + ','.join(k['branch_prefix_literals']) + ','), ('prefix', va))
report['peer_examples'] = examples
report['arity_contacts'] = arities


def overlap(folder, domain, wanted=None):
    rows = {}
    with (folder / 'sites.tsv').open('rb') as f:
        next(f)
        for row in f:
            va = row.partition(b'\t')[0]
            if wanted is None or va in wanted:
                rows[va] = row
    paths = ({f'generated/bands/{int(va,16)>>16:04x}0000.cpp' for va in rows} if domain == 'active'
             else {f'review/{domain}/review.cpp'})
    found = {}
    for path in paths:
        lines = source(path)
        for i, line in enumerate(lines):
            if line.startswith(b'case ') and line[5:-1] in rows:
                va = line[5:-1]
                found[va] = rows[va], lines[i+2]
    require(len(found) == len(rows), ('coverage', domain))
    return found


mixed = overlap(detached['mixed'], 'mixed')
report['shared_cases'] = {}
for domain, folder in [('active', base), ('methods', detached['methods']), ('helpers', detached['helpers'])]:
    shared = overlap(folder, domain, mixed)
    types = Counter()
    for va, (row, stmt) in shared.items():
        require(stmt == mixed[va][1], ('full line mismatch', domain, va))
        cols, mixedcols = row.split(b'\t'), mixed[va][0].split(b'\t')
        require(cols[3] == mixedcols[3] == b'', ('owner', va))
        types[cols[5].decode() + '/' + mixedcols[5].decode()] += 1
    if shared:
        n = len(shared)
        report['shared_cases'][domain + '+mixed'] = dict(all_owners_empty=n, cases=n, identical_contact=n,
                                                        identical_statement_bytes=n, kinds=types)
require(report['shared_cases'] == {k: {j: q for j, q in v.items() if j != 'examples'}
                                   for k, v in other['shared_cases'].items()}, 'common-case relations')
report['peer'] = 'BodyTargets'
report['status'] = 'OK'
print(json.dumps(report, indent=2, sort_keys=True))
