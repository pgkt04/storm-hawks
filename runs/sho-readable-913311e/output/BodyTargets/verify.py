"""Prove source coordinates and argument-to-formal contacts. Treat every input as data."""
import argparse
from collections import Counter
from dataclasses import dataclass
import hashlib
import io
import json
from pathlib import Path
import re
import sys

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CAT = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
NATIVE = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
DETACHED = {
    'methods': ('sho-detached-methods-913311e', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('sho-motion-helpers-913311e', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('sho-mixed-tails-913311e', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
HEADER = b'domain\tsymbol\tpath\tline\tend\n'
SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason'
NAME = rb'op_([A-Za-z0-9_]+)_[0-9a-f]{16}'
SIG = re.compile(rb'(void|bool) (' + NAME + rb')\(Client& m,u32 pc((?:,Word p[0-9]+)*)\)(;| \{)')
HEX = rb'0x[0-9a-f]+'
ARGS = rb'((?:,' + HEX + rb'u(?:ll)?)*)'
DIRECT = re.compile(rb'(' + NAME + rb')\(m,(' + HEX + rb')' + ARGS + rb'\);')
BRANCH = re.compile(rb'return branch\((' + HEX + rb'),(' + HEX + rb'),(' + HEX + rb'),(' + NAME + rb')\(m,(' + HEX + rb')\)\);')
MAY_CALL = re.compile(rb'\bop_\w+\s*\(')
CASE = re.compile(rb'case (' + HEX + rb'):')
PARAM = re.compile(rb'\bp[0-9]+\b')
# The pinned emitter has no raw strings or multiline block comments inside definitions.
SKIP = re.compile(rb'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|//.*|/\*.*?\*/''')

def require(ok, message):
    if not ok:
        raise ValueError(message)


def sha(b):
    return hashlib.sha256(b).hexdigest()


def bind_bytes(b, digest, label):
    require(sha(b) == digest, f'byte pin: {label}')
    return b


def pinned(path, digest):
    return bind_bytes(path.read_bytes(), digest, path.name)


def text(b):
    return b.decode('ascii')


def parse_sig(m):
    ret, symbol, mnemonic, formals, tail = m.groups()
    params = tuple(PARAM.findall(formals))
    require(params == tuple(b'p%d' % i for i in range(len(params))), 'formal ordering')
    return symbol, (ret, mnemonic, params), tail


@dataclass(frozen=True)
class Definition:
    path: str
    begin: int
    end: int
    sig: tuple
    digest: str
    refs: dict


def definitions(lines, path, dest):
    """Locate real signatures and balanced emitted bodies, not prototypes or namespace braces."""
    line = 0
    while line < len(lines):
        raw = lines[line]
        line += 1
        if not raw.startswith((b'void op_', b'bool op_')):
            continue
        m = SIG.fullmatch(raw)
        require(m, f'signature at {path}:{line}')
        symbol, sig, tail = parse_sig(m)
        if tail == b';':
            continue
        require(symbol not in dest, 'duplicate definition')
        begin, level = line, 1
        refs = {x: [] for x in sig[2]}
        while level and line < len(lines):
            raw = lines[line]
            line += 1
            code = SKIP.sub(b'', raw)
            require(b'/*' not in code and b'*/' not in code, 'unsupported multiline body comment')
            require(not SIG.fullmatch(code), 'interrupted body')
            level += code.count(b'{') - code.count(b'}')
            require(level >= 0, 'unbalanced body')
            for p in set(PARAM.findall(code)):
                require(p in refs, 'undeclared formal in body')
                refs[p].append(line)
        require(level == 0 and lines[line-1] == b'}', 'missing standalone closing brace')
        require(all(refs.values()), 'unused declared operand')
        dest[symbol] = Definition(path, begin, line, sig,
                                  sha(b'\n'.join(lines[begin-1:line]) + b'\n'), refs)


def contact(statement, va, mnemonic, kind, target, declared, defs):
    """Only the two literal source call forms establish an edge. Never evaluate operands."""
    d = DIRECT.fullmatch(statement)
    if d:
        symbol, mn, pc, args = d.groups()
        expected_kind, ret = b'native', b'void'
        args = tuple(args[1:].split(b',')) if args else ()
        branch = ()
    else:
        b = BRANCH.fullmatch(statement)
        if not b:
            require(kind != b'native' and not MAY_CALL.search(SKIP.sub(b'', statement)), 'unsupported operation call form')
            return None
        context, dest, resume, symbol, mn, pc = b.groups()
        require(dest == target, 'branch target literal')
        expected_kind, ret, args, branch = b'branch', b'bool', (), (context, dest, resume)
    require(kind == expected_kind and va == pc, 'wrong case or call kind')
    require(mn == mnemonic.replace(b'.', b'_'), 'wrong operation mnemonic')
    require(symbol in declared and symbol in defs, 'unresolved domain-local declaration/definition')
    body = defs[symbol]
    require(declared[symbol] == body.sig and body.sig[:2] == (ret, mn), 'prototype/definition mismatch')
    require(len(body.sig[2]) == len(args), 'operand arity')
    return symbol, args, branch, body


def wire(index):
    out = io.BytesIO()
    out.write(HEADER)
    for domain, defs in index.items():
        for sym, d in sorted(defs.items()):
            out.write(b'%s\t%s\t%s\t%d\t%d\n' % (domain.encode(), sym, d.path.encode(), d.begin, d.end))
    return out.getvalue()


def check_table(actual, expected):
    require(actual == expected, 'post kernel coordinates differ from source')


def overlaps(by_domain):
    names = {}
    for domain, defs in by_domain.items():
        for sym, body in defs.items():
            names.setdefault(sym, {})[domain] = body
    return {'distinct_spellings': len(names),
            'shared_spellings': sum(len(v) > 1 for v in names.values()),
            'different_body_bytes_for_same_spelling': sum(len({b.digest for b in v.values()}) > 1 for v in names.values()),
            'domain_sets': dict(Counter('+'.join(v) for v in names.values())),
            'detached_only': {text(s): list(v) for s, v in names.items() if 'active' not in v}}


def evidence(domain, path, n, fields, raw, hit):
    va, size, ops, owner, mn, kind, target, reason = map(text, fields)
    res = {'domain': domain, 'va': va, 'owner': owner or None, 'path': path,
           'case_line': n, 'statement_line': n + 2, 'kind': kind, 'mnemonic': mn,
           'target': target or None, 'reason': reason or None,
           'statement': text(raw.partition(b' // ')[0]), 'kernel': None}
    if hit:
        sym, operands, branch, d = hit
        res['kernel'] = {'symbol': text(sym), 'path': d.path, 'line': d.begin,
                         'end': d.end, 'source_sha256': d.digest, 'operands': [
                             {'formal': text(p), 'literal': text(a), 'references': d.refs[p]}
                             for p, a in zip(d.sig[2], operands)],
                         'branch_prefix_literals': list(map(text, branch))}
    return res


def rows(stream, expected):
    digest = hashlib.sha256()
    header = stream.readline()
    require(header.rstrip(b'\r\n') == SITE_HEADER, 'site header')
    digest.update(header)
    for raw in stream:
        digest.update(raw)
        fields = raw.rstrip(b'\r\n').split(b'\t')
        require(len(fields) == 8, 'site row width')
        yield fields
    require(digest.hexdigest() == expected, 'site byte pin')


def shared_cases(capture, domains):
    groups = {}
    for va, observations in sorted(capture.items()):
        order = [d for d in domains if d in observations]
        if len(order) < 2:
            continue
        group = groups.setdefault('+'.join(order), {'cases': 0, 'all_owners_empty': 0, 'identical_statement_bytes': 0,
            'identical_contact': 0, 'kinds': Counter(), 'examples': {}})
        values = [observations[d] for d in order]
        kind = '/'.join(text(v[3]) for v in values)
        group['cases'] += 1
        group['all_owners_empty'] += all(not v[2] for v in values)
        group['identical_statement_bytes'] += len({v[4] for v in values}) == 1
        group['identical_contact'] += len({v[5] for v in values}) == 1
        group['kinds'][kind] += 1
        if kind not in group['examples']:
            group['examples'][kind] = {'va': text(va), 'cases': {d: [v[0], v[1]] for d, v in zip(order, values)}}
    return groups


def cases(domain, files, iterator, defs, selected, capture=None):
    counts, signatures, samples, selected_rows = Counter(), Counter(), {}, []
    graph = hashlib.sha256()
    last_pc = -1
    hitdefs = set()
    for path, lines in files:
        prototypes = {}
        assigned_statement = -1
        for i, raw in enumerate(lines):
            if i == assigned_statement:
                continue
            if raw.startswith((b'void op_', b'bool op_')) and raw.endswith(b';'):
                m = SIG.fullmatch(raw)
                require(m, 'malformed declaration')
                sym, sig, _ = parse_sig(m)
                require(sym in defs and sig == defs[sym].sig, 'wrong local declaration')
                require(prototypes.setdefault(sym, sig) == sig, 'conflicting translation-unit prototypes')
                continue
            if not raw.startswith(b'case '):
                if b'op_' in raw and MAY_CALL.search(SKIP.sub(b'', raw)):
                    require(domain != 'active' and SIG.fullmatch(raw) and raw.endswith(b' {'), 'operation outside a physical case statement')
                continue
            m = CASE.fullmatch(raw)
            require(m and i + 2 < len(lines), 'invalid case envelope')
            fields = next(iterator, None)
            require(fields is not None, 'extra case')
            va, size, ops, owner, mnemonic, kind, target, _ = fields
            require(m[1] == va and int(va, 16) > last_pc, 'case coordinate/order does not match ledger')
            last_pc = int(va, 16)
            require(lines[i+1] == b'// guest %s size=%s ops=%s kind=%s' % (va, size, ops, kind), 'guest comment does not match ledger')
            assigned_statement = i + 2
            st = lines[assigned_statement]
            h = contact(st, va, mnemonic, kind, target, prototypes, defs)
            classification = text(kind) + ('/operation' if h else '/inline')
            counts[classification] += 1
            # Detached ledgers are small; retain active details only at their candidate overlaps.
            if capture is not None and (domain != 'active' or va in capture):
                hitkey = (h[0], h[1], h[2], h[3].digest) if h else None
                capture.setdefault(va, {})[domain] = (path, i+1, owner, kind, st, hitkey)
            # The complete literal statement is hashed, even for a non-kernel case.
            # Explicit separators make the sequence reproducible and unambiguous.
            graph.update(b'%s\t%s\t%d\t%d\t%s\t%s\t%s\t' % (domain.encode(), path.encode(), i+1, i+3, va, kind, owner))
            if h:
                sym, args, _, d = h
                graph.update(b'%s\t%s\t%d\t%d\t%s' % (sym, d.path.encode(), d.begin, d.end, b','.join(args)))
                signatures[len(args)] += 1
                hitdefs.add(sym)
            graph.update(b'\t' + st + b'\n')
            keys = [classification]
            if h and not owner and domain == 'active':
                keys.append('ownerless/' + text(kind))
            if any(k not in samples for k in keys) or (domain, va) in selected:
                detail = evidence(domain, path, i+1, fields, st, h)
                for k in keys:
                    samples.setdefault(k, detail)
                if (domain, va) in selected:
                    selected_rows.append(detail)
    require(next(iterator, None) is None, 'site ledger has extra rows')
    require(hitdefs == defs.keys(), 'unreferenced definition')
    return {'definitions': len(defs), 'cases': sum(counts.values()), 'kinds': dict(counts),
            'operation_contacts': sum(signatures.values()), 'arity_histogram': dict(signatures),
            'relation_sha256': graph.hexdigest(), 'examples': samples}, selected_rows


def controls():
    """Invented identifiers and literal text only. No generated C++ is interpreted."""
    sym = b'op_SAMPLE_1111111111111111'
    signature = b'void ' + sym + b'(Client& m,u32 pc,Word p0)'
    lines = [signature + b';', signature + b' {', b'    if (p0) {', b'        note("}"); // }', b'    }', b'}']
    defs = {}; definitions(lines, 'a.cpp', defs)
    d = defs[sym]; declared = {sym: d.sig}
    require((d.begin, d.end, d.refs) == (2, 6, {b'p0': [3]}), 'nested guard fixture')
    def call(st=None, pc=b'0x101', mn=b'SAMPLE', kind=b'native', dec=declared, local=defs):
        if st is None:
            st = sym + b'(m,0x101,0x21u);'
        return contact(st, pc, mn, kind, b'', dec, local)
    left = call(); changed = call(sym + b'(m,0x101,0x12u);')
    require(left[1] == (b'0x21u',) and changed[1] == (b'0x12u',), 'literal change was collapsed')
    other = {}; definitions([b''] + lines, 'b.cpp', other)
    require(call(local=other)[3].path != left[3].path and call(local=other)[3].begin != left[3].begin, 'cross-domain collapse')
    require(call(b'return stop(0x101,"x","op_SAMPLE_1111111111111111(m");', kind=b'stop') is None, 'inline string counted')
    rejected = []
    def deny(name, action):
        try:
            action()
        except ValueError:
            rejected.append(name)
        else:
            raise ValueError('control accepted: ' + name)
    deny('duplicate-body', lambda: definitions(lines, 'same.cpp', defs))
    deny('unterminated-body', lambda: definitions(lines[:-1], 'a.cpp', {}))
    deny('wrong-case-literal', lambda: call(pc=b'0x102'))
    deny('cross-domain-only-symbol', lambda: call(local={}))
    deny('missing-forward-declaration', lambda: call(dec={}))
    deny('declaration-signature', lambda: call(dec={sym: (b'bool', b'SAMPLE', ())}))
    deny('omitted-operand', lambda: call(sym + b'(m,0x101);'))
    deny('nonliteral-operand', lambda: call(sym + b'(m,0x101,p0);'))
    deny('wrong-mnemonic', lambda: call(mn=b'OTHER'))
    deny('wrong-site-kind', lambda: call(kind=b'stop'))
    bsym = b'op_EXAMPLE_2222222222222222'; blines = [b'bool ' + bsym + b'(Client& m,u32 pc) {', b'    return true;', b'}']
    bdefs = {}; definitions(blines, 'b.cpp', bdefs)
    branch = b'return branch(0xaa,0xbb,0xcc,' + bsym + b'(m,0x101));'
    def branch_at(target):
        return contact(branch, b'0x101', b'EXAMPLE', b'branch', target, {bsym: bdefs[bsym].sig}, bdefs)
    require(branch_at(b'0xbb')[2] == (b'0xaa', b'0xbb', b'0xcc'), 'branch literal order')
    deny('wrong-ledger-branch-target', lambda: branch_at(b'0xaa'))
    original = wire({'active': defs, 'mixed': other})
    deny('stale-inclusive-end', lambda: check_table(original.replace(b'a.cpp\t2\t6', b'a.cpp\t2\t5'), original))
    deny('dropped-domain-overlap', lambda: check_table(wire({'active': defs}), original))
    deny('cross-domain-coordinate-swap', lambda: check_table(original.replace(b'a.cpp\t2\t6', b'b.cpp\t3\t7'), original))
    # An equal-width body or call rewrite can retain every coordinate and arity. Byte binding still rejects it.
    unit = b'\n'.join(lines + [sym + b'(m,0x101,0x21u);']) + b'\n'
    deny('same-width-operand-substitution', lambda: bind_bytes(unit.replace(b'0x21u', b'0x12u'), sha(unit), 'operand fixture'))
    deny('same-width-body-edit', lambda: bind_bytes(unit.replace(b'note(', b'vote('), sha(unit), 'body fixture'))
    deny('stale-external-pin', lambda: bind_bytes(unit, '0' * 64, 'external fixture'))
    fields = [b'0x101', b'1', b'2', b'0x101', b'SAMPLE', b'native', b'', b'']
    line = sym + b'(m,0x101,0x21u);'
    case = [lines[0], b'case 0x101:', b'// guest 0x101 size=1 ops=2 kind=native', line]
    deny('extra-unassigned-invocation', lambda: cases('active', [('a.cpp', case + [line])], iter([fields]), defs, set()))
    return {'accepted': ['prototype-not-body', 'inclusive-closing-brace', 'quoted/comment-braces',
                         'ordered-literal-preservation', 'same-symbol-independent-domains', 'inline-not-kernel', 'branch-prefix-order'], 'rejected': rejected}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, required=True); p.add_argument('--baseline', type=Path, required=True)
    for key in ('baseline-sha', 'baseline-catalog-sha', 'baseline-index-sha'):
        p.add_argument('--' + key, required=True)
    p.add_argument('--post', type=Path); p.add_argument('--post-sha'); p.add_argument('--emit-kernels', type=Path)
    p.add_argument('--at', action='append', default=[], metavar='DOMAIN:0xVA')
    a = p.parse_args(); require(bool(a.post) == bool(a.post_sha), 'post and external post-sha must be paired')
    require((a.baseline_sha, a.baseline_catalog_sha, a.baseline_index_sha) == (SITES, CAT, INDEX), 'stale baseline argument pin')
    root = a.root; baseline = root / a.baseline; native = root / 'runs/sho-native-fields-913311e'
    index = json.loads(pinned(baseline.parent / 'INDEX.json', INDEX))['integrity']
    catalog = json.loads(pinned(baseline / 'generated.json', CAT))['files']
    manifest = json.loads(pinned(native / 'source-manifest.json', NATIVE))
    require(manifest['snapshot_index_sha256'] == INDEX and index['generated/generated.json'] == CAT and
            index['generated/sites.tsv'] == catalog['sites.tsv'] == SITES, 'unbound input manifest')
    post = root / a.post if a.post else None
    entries = {}
    if post:
        c = json.loads(pinned(post / 'review/catalog.json', a.post_sha))
        require(c['schema'] == 1 and c['scope'] == 'static-source-review' and c['linked_index'] == INDEX and c['source_manifest'] == NATIVE and
                c['runtime_authority'] is False and c['observed_gameplay'] is False, 'post receipt scope')
        entries = c['files']
    selected = set()
    for s in a.at:
        d, va = s.split(':'); require(d in ('active', *DETACHED) and re.fullmatch('0x(?:0|[1-9a-f][0-9a-f]*)', va), 'bad coordinate')
        selected.add((d, va.encode()))
    active_files = manifest['files']
    def active_lines(path):
        key = path.removeprefix('generated/')
        require(catalog[key] == active_files[path], 'active catalog/compiler source mismatch')
        return pinned((post or native) / path, active_files[path]).splitlines()
    operations = sorted(k for k in active_files if re.fullmatch(r'generated/operations/[0-9a-f]+\.cpp', k))
    bands = sorted(k for k in active_files if re.fullmatch(r'generated/bands/[0-9a-f]{8}\.cpp', k))
    require(len(operations) == 16 and len(bands) == 75, 'emitted source inventory')
    active_defs = {}; by_domain = {'active': active_defs}; report = {}; matches = []; capture = {}
    for k in operations:
        definitions(active_lines(k), k, active_defs)
    for domain, (run, manifest_pin) in DETACHED.items():
        directory = root / 'runs' / run / 'sources'
        if post:
            require(entries[domain + '/manifest.json'] == manifest_pin, 'detached manifest catalog pin')
            directory = post / 'review' / domain
        receipt = json.loads(pinned(directory / 'manifest.json', manifest_pin))
        require(receipt['linked'] is False and receipt['runtime_authority'] is False, 'detached scope')
        files = receipt['files']; path = f'review/{domain}/review.cpp'
        if post:
            require(all(entries[domain + '/' + k] == files[k] for k in ('review.cpp', 'sites.tsv')), 'detached source catalog pin')
        lines = pinned(directory / 'review.cpp', files['review.cpp']).splitlines(); defs = {}; by_domain[domain] = defs
        definitions(lines, path, defs)
        require(len(defs) == receipt['kernels'], 'detached kernel census')
        with (directory / 'sites.tsv').open('rb') as f:
            report[domain], hits = cases(domain, [(path, lines)], rows(f, files['sites.tsv']), defs, selected, capture)
            matches.extend(hits)
        require(report[domain]['cases'] == receipt['rows'], 'detached case census')
    with (baseline / 'sites.tsv').open('rb') as f:
        report['active'], hits = cases('active', ((k, active_lines(k)) for k in bands), rows(f, SITES), active_defs, selected, capture)
        matches.extend(hits)
    require(len(matches) == len(selected), 'no case at requested coordinate in its domain')
    matches.sort(key=lambda row: (tuple(by_domain).index(row['domain']), int(row['va'], 16)))
    tsv = wire(by_domain)
    if post:
        check_table(pinned(post / 'review/kernels.tsv', entries['kernels.tsv']), tsv)
    control_results = controls()
    if a.emit_kernels:
        a.emit_kernels.write_bytes(tsv)
    return {'schema': 1, 'scope': 'static-source-kernel-contact', 'runtime_authority': False, 'observed_gameplay': False,
            'pins': {'index': INDEX, 'catalog': CAT, 'sites': SITES, 'compiler_manifest': NATIVE, **{d: x[1] for d, x in DETACHED.items()}},
            'post_catalog_sha256': a.post_sha, 'kernel_tsv_sha256': sha(tsv), 'kernel_tsv_bytes': len(tsv), 'domains': report,
            'requested': matches, 'overlaps': overlaps(by_domain), 'shared_cases': shared_cases(capture, by_domain), 'controls': control_results}

if __name__ == '__main__':
    try:
        print(json.dumps(main(), indent=2, sort_keys=True))
    except (ValueError, KeyError, OSError) as exc:
        print('rejected: ' + str(exc), file=sys.stderr)
        raise SystemExit(1)
