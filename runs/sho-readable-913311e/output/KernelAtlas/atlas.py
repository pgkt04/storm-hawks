"""Static physical index of generated kernel definitions and their literal case contacts."""
import argparse
from collections import Counter
from dataclasses import dataclass, field
from hashlib import sha256
from io import BytesIO
import json
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CATALOG = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
COMPILER = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
DETACHED = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
HEADER = b'domain\tsymbol\tpath\tline\tend\n'
SITES_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
SIGNATURE = re.compile(rb'(void|bool) (op_([A-Za-z0-9_]+)_([0-9a-f]{16}))\(Client& m,u32 pc((?:,Word p[0-9]+)*)\)(;| \{)')
PARAM = re.compile(rb'\bp([0-9]+)\b')
STEP = re.compile(rb'    (?:Header)?Step s\(m,pc,([0-9]+)\);')
CALL = re.compile(rb'(op_[A-Za-z0-9_]+)\(m,(0x[0-9a-f]+)((?:,0x[0-9a-f]+u)*)\);')
BRANCH = re.compile(rb'return branch\((0x[0-9a-f]+),(0x[0-9a-f]+),(0x[0-9a-f]+),(op_[A-Za-z0-9_]+|compare_string_byte|(?:move|store)_string<[124]>)\(m,(0x[0-9a-f]+)\)\);')
INLINE = {b'ret': b'return ret(', b'call': b'return call(', b'stop': b'return stop(',
          b'service': b'local_call(', b'invoke': b'text_calls::invoke(', b'bind': b'text_calls::bind(',
          b'data': (b'load_npos_cell(', b'load_command_cell('), b'initializer': b'return initialize_c(',
          b'switch': b'return table_branch<'}


class Mismatch(ValueError):
    pass


def check(ok, what):
    if not ok:
        raise Mismatch(what)


def digest(data):
    return sha256(data).hexdigest()


def pinned(path, expected):
    check(path.is_file() and not path.is_symlink() and path.stat().st_nlink == 1, f'non-regular or aliased: {path}')
    raw = path.read_bytes()
    check(digest(raw) == expected, f'wrong digest: {path}')
    return raw


def text_lines(raw):
    check(raw.isascii() and raw.endswith(b'\n') and b'\r' not in raw, 'source framing')
    return raw.split(b'\n')


@dataclass
class Kernel:
    path: str
    start: int
    end: int
    signature: bytes
    mnemonic: bytes
    branch: bool
    size: bytes | None
    uses: list
    body_sha: str
    contacts: object = field(default_factory=sha256)
    declarations: int = 0
    calls: int = 0
    first: str = ''


def definitions(lines, path, kernels, shard=None):
    for i, line in enumerate(lines):
        if not line.startswith((b'void op_', b'bool op_')) or line.endswith(b';'):
            continue
        sig = SIGNATURE.fullmatch(line)
        check(sig and sig[6] == b' {', 'bad definition')
        ret, symbol, mnemonic, suffix, args, _ = sig.groups()
        check(symbol not in kernels, 'duplicate definition')
        check(shard is None or suffix.startswith(shard), 'wrong definition shard')
        arity = args.count(b',')
        check(args == b''.join(b',Word p%d' % j for j in range(arity)), 'formal order')
        end = lines.index(b'}', i + 1)
        check(end > i + 1, 'empty body')
        uses = [[] for _ in range(arity)]
        for j in range(i + 1, end):
            row = lines[j]
            check(row.startswith(b'    ') and row.endswith(b';') and row.count(b'{') == row.count(b'}')
                  and b'op_' not in row and b'//' not in row and b'/*' not in row and b'"' not in row,
                  'body layout')
            for ref in PARAM.finditer(row):
                index = int(ref[1])
                check(index < arity and ref[1] == str(index).encode(), 'unknown parameter')
                uses[index].append(f'{j+1}:{ref.start()+1}')
        check(all(uses), 'unreferenced parameter')
        step = STEP.fullmatch(lines[i + 1])
        check(step or lines[i + 1].startswith((b'    popfd(', b'    pushfd(', b'    guest_cpuid(')), 'body prologue')
        body = b'\n'.join(lines[i:end+1]) + b'\n'
        kernels[symbol] = Kernel(path, i+1, end+1, line[:-2] + b';', mnemonic, ret == b'bool',
                                 step[1] if step else None, uses, digest(body))


def contact(stmt, va, kind, owner, target):
    if kind == b'native':
        m = CALL.fullmatch(stmt)
        check(m and m[2] == va, 'native call or pc')
        return m[1], m[3].count(b',')
    if kind == b'branch':
        m = BRANCH.fullmatch(stmt)
        check(m and m[2] == target and m[1] in (owner or b'0x0', target) and m[5] == va, 'branch operands')
        return (m[4], 0) if m[4].startswith(b'op_') else (None, 0)
    check(kind in INLINE and stmt.startswith(INLINE[kind]) and b'op_' not in stmt, 'inline shape')
    return None, 0


def scan(lines, path, kernels, sites, stats):
    declared = {}
    called = set()
    path_bytes = path.encode()
    for i, line in enumerate(lines):
        if line == b'#include "repe_cmpsb.hpp"':
            check(declared.keys() == called, 'unused local declaration')
            declared.clear()
            called.clear()
            stats['sections'] += 1
        elif line.startswith((b'void op_', b'bool op_')):
            sig = SIGNATURE.fullmatch(line)
            check(sig and sig[2] in kernels, 'unresolved signature')
            if sig[6] == b';':
                symbol = sig[2]
                kernel = kernels[symbol]
                check(line == kernel.signature and symbol not in declared, 'declaration mismatch')
                kernel.declarations += 1
                declared[symbol] = i+1
        elif line.startswith(b'case '):
            row = sites.readline()
            check(row.endswith(b'\n'), 'missing site')
            va, size, ops, owner, mnemonic, kind, target, _ = row[:-1].split(b'\t')
            if line != b'case ' + va + b':' or lines[i+1] != b'// guest %s size=%s ops=%s kind=%s' % (va, size, ops, kind):
                raise Mismatch(f'case/site mismatch: {path}:{i+1}')
            stmt = lines[i+2]
            symbol, arity = contact(stmt, va, kind, owner, target)
            if symbol is None:
                stats['inline:' + kind.decode()] += 1
                continue
            if symbol not in declared:
                raise Mismatch(f'no local declaration: {path}:{i+3}')
            called.add(symbol)
            kernel = kernels[symbol]
            check(kernel.branch == (kind == b'branch'), 'wrong return type')
            check(kernel.mnemonic == mnemonic.replace(b'.', b'_'), 'mnemonic')
            check(kernel.size is None or kernel.size == size, 'step width')
            check(len(kernel.uses) == arity, 'actual arity')
            kernel.calls += 1
            kernel.contacts.update(b'%s\t%d\t%d\t%s\t%s\n' % (path_bytes, declared[symbol], i+1, va, stmt))
            if not kernel.first:
                kernel.first = f'{path}:{declared[symbol]}:{i+1}:{va.decode()}:{stmt.decode()}'
            stats['branch' if kernel.branch else 'native'] += 1
            if not owner:
                stats['ownerless_contacts'] += 1
        elif b'op_' in line:
            check(i >= 2 and lines[i-2].startswith(b'case '), 'stray operation token')
    check(declared.keys() == called, 'unused local declaration')


def tabulate(domain, kernels, index, ledger):
    for symbol, k in sorted(kernels.items()):
        check(k.calls and k.declarations, 'unreferenced definition')
        base = f'{domain}\t{symbol.decode()}\t{k.path}\t{k.start}\t{k.end}'
        index.write((base + '\n').encode())
        refs = ';'.join(','.join(hits) for hits in k.uses)
        ledger.write((f'{base}\t{k.body_sha}\t{len(k.uses)}\t{refs}\t{k.declarations}\t{k.calls}\t'
                      f'{k.contacts.hexdigest()}\t{k.first}\n').encode())


def matches(actual, expected, what):
    check(actual == expected, what)


def post_catalog(data):
    files = data['files']
    check(type(data['schema']) is int and isinstance(files, dict), 'catalog types')
    check(data.get('observed_gameplay') is False and data.get('runtime_authority') is False, 'authority')
    matches(data, dict(schema=1, scope='static-source-review', linked_index=INDEX,
                       source_manifest=COMPILER, runtime_authority=False, observed_gameplay=False, files=files), 'catalog schema')
    return files


def verify_table(project, files, expected):
    matches(files['kernels.tsv'], digest(expected), 'catalog kernel digest')
    matches(pinned(project / 'review/kernels.tsv', files['kernels.tsv']), expected, 'physical index')


def controls(physical):
    rejected = {}
    def deny(name, reason, fn, *args):
        try:
            fn(*args)
        except Mismatch as exc:
            check(str(exc) == reason, f'wrong denial for {name}')
            rejected[name] = reason
        else:
            raise Mismatch('accepted control: ' + name)

    # Invented text only. No guest-derived snippets are executed or interpreted.
    op = b'op_EXAMPLE_1111111111111111'
    signature = b'void ' + op + b'(Client& m,u32 pc,Word p0,Word p1)'
    body = [signature + b' {', b'    Step s(m,pc,3);', b'    pair(p0,p1);', b'}']
    decl = signature + b';'
    case = [decl, b'case 0x12:', b'// guest 0x12 size=3 ops=1 kind=native', op + b'(m,0x12,0xau,0xbu);']
    site = b'0x12\t3\t1\t\tEXAMPLE\tnative\t\t\n'
    def project(src, calls):
        defs = {}
        definitions(src, 'example.cpp', defs, b'1')
        scan(calls, 'example-band.cpp', defs, BytesIO(site), Counter())
        tsv, ledger = BytesIO(), BytesIO()
        tabulate('example', defs, tsv, ledger)
        return tsv.getvalue(), ledger.getvalue()
    expected, proof = project(body, case)
    check(expected == b'example\t' + op + b'\texample.cpp\t1\t4\n', 'fixture extent')
    deny('declaration_only', 'unresolved signature', project, [decl], case)
    deny('duplicate', 'duplicate definition', project, body + body, case)
    deny('wrong_shard', 'wrong definition shard', definitions, body, 'example.cpp', {}, b'2')
    deny('formal_gap', 'formal order', project, [body[0].replace(b'p1', b'p2'), *body[1:]], case)
    deny('unused', 'unreferenced parameter', project, [*body[:2], b'    pair(p0,p0);', b'}'], case)
    deny('unknown', 'unknown parameter', project, [*body[:2], b'    pair(p2,p1);', b'}'], case)
    deny('comment_as_operand', 'body layout', project, [*body[:2], b'    pair(p0,p0); // p1;', b'}'], case)
    deny('wrong_decl', 'declaration mismatch', project, body, [decl.replace(b'void', b'bool'), *case[1:]])
    deny('missing_decl', 'no local declaration: example-band.cpp:3', project, body, case[1:])
    deny('wrong_pc', 'native call or pc', project, body, [*case[:3], case[3].replace(b'0x12', b'0x13')])
    deny('arity', 'actual arity', project, body, [*case[:3], case[3].replace(b',0xau', b'')])
    deny('inline', 'native call or pc', project, body, [*case[:3], b'pair(m,0x12,0xau,0xbu);'])
    deny('width', 'step width', project, [body[0], b'    Step s(m,pc,2);', *body[2:]], case)
    deny('branch', 'branch operands', contact, b'return branch(0x0,0x55,0x14,' + op + b'(m,0x12));', b'0x12', b'branch', b'', b'0x56')
    direct = b'return branch(0x0,0x12,0x14,move_string<4>(m,0x12));'
    check(contact(direct, b'0x12', b'branch', b'', b'0x12') == (None, 0), 'inline branch classified as definition')
    swapped = project(body, [*case[:3], op + b'(m,0x12,0xbu,0xau);'])
    deny('swapped_actuals', 'contact receipt', matches, swapped[1], proof, 'contact receipt')
    swapped_body = project([*body[:2], b'    pair(p1,p0);', b'}'], case)
    deny('swapped_formal_uses', 'body receipt', matches, swapped_body[1], proof, 'body receipt')
    deny('bad_end', 'physical index', matches, expected.replace(b'\t4\n', b'\t3\n'), expected, 'physical index')
    deny('domain_leak', 'physical index', matches, expected.replace(b'example\t', b'active\t'), expected, 'physical index')
    if physical:
        with TemporaryDirectory(dir=physical) as folder:
            project_dir = Path(folder)
            review = project_dir / 'review'
            review.mkdir()
            table = review / 'kernels.tsv'
            catalog = review / 'catalog.json'
            manifest = dict(schema=1, scope='static-source-review', linked_index=INDEX,
                            source_manifest=COMPILER, runtime_authority=False, observed_gameplay=False,
                            files={'kernels.tsv': digest(expected)})
            table.write_bytes(expected)
            pin = json.dumps(manifest).encode()
            catalog.write_bytes(pin)
            files = post_catalog(json.loads(pinned(catalog, digest(pin))))
            verify_table(project_dir, files, expected)
            table.write_bytes(expected.replace(b'\t4\n', b'\t3\n'))
            deny('disk_stale_index', f'wrong digest: {table}', verify_table, project_dir, files, expected)
            manifest['files']['kernels.tsv'] = digest(table.read_bytes())
            changed = json.dumps(manifest).encode()
            catalog.write_bytes(changed)
            deny('disk_stale_catalog', f'wrong digest: {catalog}', pinned, catalog, digest(pin))
            refreshed = post_catalog(json.loads(pinned(catalog, digest(changed))))
            deny('disk_resigned_wrong_end', 'catalog kernel digest', verify_table, project_dir, refreshed, expected)
            for name, before, after in [('literal', case, [*case[:3], op + b'(m,0x12,0xbu,0xau);']),
                                        ('body', body, [*body[:2], b'    pair(p1,p0);', b'}'])]:
                path = project_dir / (name + '.cpp')
                original = b'\n'.join(before) + b'\n'
                path.write_bytes(original)
                check(pinned(path, digest(original)) == original, 'fixture bytes')
                path.write_bytes(b'\n'.join(after) + b'\n')
                deny('disk_changed_' + name, f'wrong digest: {path}', pinned, path, digest(original))
            for key in rejected:
                if key.startswith('disk_'):
                    rejected[key] = rejected[key].replace(str(project_dir), '<fixture>').replace('\\', '/')
    return rejected


def run(args):
    matches((args.baseline_sha, args.baseline_catalog_sha, args.baseline_index_sha), (SITES, CATALOG, INDEX), 'baseline pins')
    base = args.baseline
    signed = json.loads(pinned(base.parent / 'INDEX.json', INDEX))['integrity']
    matches((signed['generated/generated.json'], signed['generated/sites.tsv']), (CATALOG, SITES), 'index chain')
    catalog = json.loads(pinned(base / 'generated.json', CATALOG))['files']
    matches(catalog['sites.tsv'], SITES, 'catalog sites')
    runs = args.root / 'runs'
    compiler = json.loads(pinned(runs / 'sho-native-fields-913311e/source-manifest.json', COMPILER))
    matches(compiler['snapshot_index_sha256'], INDEX, 'compiler chain')
    check(bool(args.post) == bool(args.post_sha), 'post and external pin required together')
    if args.post:
        pinned(args.post / 'source-manifest.json', COMPILER)
        files = post_catalog(json.loads(pinned(args.post / 'review/catalog.json', args.post_sha)))

    def source(folder, name, expected, rel):
        raw = pinned(folder / name, expected)
        if rel.startswith('generated/'):
            matches(compiler['files'][rel], expected, 'compiler pin: ' + rel)
        elif args.post:
            matches(files[rel.removeprefix('review/')], expected, 'review pin: ' + rel)
        if args.post:
            matches(pinned(args.post / rel, expected), raw, 'changed bytes: ' + rel)
        return raw

    report = {'scope': 'static-kernel-contacts', 'runtime_authority': False, 'observed_gameplay': False,
              'controls': controls(args.physical), 'domains': {}, 'post': args.post_sha, 'index': INDEX, 'compiler': COMPILER}
    index = BytesIO(HEADER)
    index.seek(0, 2)
    ledger = BytesIO()
    ledger.write(HEADER[:-1] + b'\tbody_sha256\tarity\tformal_refs_line_column\tdeclarations\tcalls\tcontacts_sha256\tfirst_contact\n')
    seen = {}
    previous = {}
    for domain in ('active', *DETACHED):
        kernels = {}
        stats = Counter()
        if domain == 'active':
            shards = sorted(k for k in catalog if k.startswith('operations/'))
            bands = sorted(k for k in catalog if k.startswith('bands/'))
            check(len(shards) == 16 and len(bands) == 75, 'active source census')
            for name in shards:
                path = 'generated/' + name
                lines = text_lines(source(base, name, catalog[name], path))
                definitions(lines, path, kernels, Path(name).stem.encode())
            sites = BytesIO(pinned(base / 'sites.tsv', SITES))
            matches(sites.readline(), SITES_HEADER, 'sites header')
            for name in bands:
                path = 'generated/' + name
                lines = text_lines(source(base, name, catalog[name], path))
                scan(lines, path, kernels, sites, stats)
            matches(len(kernels), 7858, 'active kernel count')
        else:
            snapshot, pin = DETACHED[domain]
            folder = runs / f'sho-{snapshot}-913311e/sources'
            prefix = f'review/{domain}/'
            manifest = json.loads(source(folder, 'manifest.json', pin, prefix + 'manifest.json'))
            check(manifest['linked'] is False and manifest['runtime_authority'] is False, 'not detached')
            path = prefix + 'review.cpp'
            lines = text_lines(source(folder, 'review.cpp', manifest['files']['review.cpp'], path))
            definitions(lines, path, kernels)
            matches(len(kernels), manifest['kernels'], 'detached kernel count')
            sites = BytesIO(source(folder, 'sites.tsv', manifest['files']['sites.tsv'], prefix + 'sites.tsv'))
            matches(sites.readline(), SITES_HEADER, 'sites header')
            scan(lines, path, kernels, sites, stats)
        check(not sites.read(1), 'sites without physical cases')
        tabulate(domain, kernels, index, ledger)
        for name, k in kernels.items():
            matches(seen.setdefault(name, k.body_sha), k.body_sha, 'different bodies for same symbol')
        stats['definitions'] = len(kernels)
        stats['declarations'] = sum(k.declarations for k in kernels.values())
        stats['contacts'] = sum(k.calls for k in kernels.values())
        stats['word_actuals'] = sum(k.calls * len(k.uses) for k in kernels.values())
        stats['word_formals'] = sum(len(k.uses) for k in kernels.values())
        stats['word_references'] = sum(sum(map(len, k.uses)) for k in kernels.values())
        stats['cases'] = stats['contacts'] + sum(n for key, n in stats.items() if key.startswith('inline:'))
        report['domains'][domain] = {'counts': dict(stats), 'same_body_as': {k: len(v & kernels.keys()) for k, v in previous.items()},
                                    'arity_histogram': dict(Counter(len(k.uses) for k in kernels.values()))}
        previous[domain] = set(kernels)
    report['unique_symbols'] = len(seen)
    outputs = {'kernels.tsv': index.getvalue(), 'contacts.tsv': ledger.getvalue()}
    if args.post:
        verify_table(args.post, files, outputs['kernels.tsv'])
    report['outputs'] = {k: {'sha256': digest(v), 'rows': v.count(b'\n') - 1, 'bytes': len(v)} for k, v in outputs.items()}
    if args.emit:
        for name, data in outputs.items():
            (args.emit / name).write_bytes(data)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--root', required=True, type=Path)
    parser.add_argument('--baseline', required=True, type=Path)
    for opt in ['--baseline-sha', '--baseline-catalog-sha', '--baseline-index-sha']:
        parser.add_argument(opt, required=True)
    parser.add_argument('--post', type=Path)
    parser.add_argument('--post-sha')
    parser.add_argument('--emit', type=Path, help='existing directory for optional pre-only TSV evidence')
    parser.add_argument('--physical', type=Path, help='scratch directory for pre-only invented on-disk controls')
    args = parser.parse_args()
    try:
        check(not (args.post and (args.emit or args.physical)), 'read-only post')
        result = run(args)
    except (OSError, ValueError, KeyError, TypeError, IndexError) as error:
        print(json.dumps({'error': str(error)}, sort_keys=True), file=sys.stderr)
        return 1
    print(json.dumps(result, indent=2, sort_keys=True))
    return 0


if __name__ == '__main__':
    sys.exit(main())
