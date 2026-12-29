"""W45 compiler snapshot -> W47 sealed private kit -> optional W48 exact delta.

Only static file/line/record correspondence. No project imports, builds or execution.
"""
import argparse
from collections import Counter, defaultdict
import ctypes
from ctypes import wintypes
from hashlib import file_digest, sha256
import json
import os
from pathlib import Path
import posixpath
import re
import stat
from tempfile import TemporaryDirectory

INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
BASE = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TRIAL = 'a21f8dc4bcfa0a484965e68a252fc8d9b49373e3744a55bc30691695117405c7'
ROOT = 'source-manifest.json'
CAT = 'review/catalog.json'
DETACHED = ('methods', 'helpers', 'mixed')


def need(condition, reason):
    if not condition:
        raise ValueError(reason)


def digest(path):
    with path.open('rb') as f:
        return file_digest(f, 'sha256').hexdigest()


def unique(pairs):
    d = dict(pairs)
    need(len(d) == len(pairs), 'duplicate JSON key')
    return d


def sealed(path, pin):
    raw = path.read_bytes()
    need(sha256(raw).hexdigest() == pin, 'pin: '+str(path))
    return json.loads(raw, object_pairs_hook=unique)


# Standard Windows filesystem metadata only. No game libraries or executable inputs.
if os.name == 'nt':
    class StreamInfo(ctypes.Structure):
        _fields_ = [('size', ctypes.c_longlong), ('name', ctypes.c_wchar * 296)]

    win = ctypes.WinDLL('kernel32', use_last_error=True)
    first = win.FindFirstStreamW
    first.argtypes = [wintypes.LPCWSTR, ctypes.c_int, ctypes.POINTER(StreamInfo), wintypes.DWORD]
    first.restype = wintypes.HANDLE
    following = win.FindNextStreamW
    following.argtypes = [wintypes.HANDLE, ctypes.POINTER(StreamInfo)]
    following.restype = wintypes.BOOL
    close = win.FindClose
    close.argtypes = [wintypes.HANDLE]
    close.restype = wintypes.BOOL


def streams(item, directory):
    names = []
    data = StreamInfo()
    handle = first(str(item), 0, ctypes.byref(data), 0)
    if handle == ctypes.c_void_p(-1).value:
        error = ctypes.get_last_error()
    else:
        try:
            names.append(data.name)
            while following(handle, ctypes.byref(data)):
                names.append(data.name)
            error = ctypes.get_last_error()
        finally:
            close(handle)
    if error != 38:  # ERROR_HANDLE_EOF
        raise ctypes.WinError(error)
    need(names == ([] if directory else ['::$DATA']), 'unexpected stream: '+str(item))


def scan(root):
    files, dirs = {}, set()
    pending = [root]
    while pending:
        item = pending.pop()
        info = item.lstat()
        name = item.relative_to(root).as_posix()
        need(not getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT,
             'reparse point: '+name)
        if os.name == 'nt':
            streams(item, stat.S_ISDIR(info.st_mode))
        if stat.S_ISDIR(info.st_mode):
            if item != root:
                dirs.add(name)
            pending.extend(item.iterdir())
        else:
            need(stat.S_ISREG(info.st_mode) and info.st_nlink == 1, 'not a standalone file: '+name)
            files[name] = info.st_size
    return files, dirs


def summary(sizes, pins):
    h = sha256()
    for name in sorted(pins):
        h.update(f'{name}\t{sizes[name]}\t{pins[name]}\n'.encode('ascii'))
    return dict(files=len(pins), bytes=sum(sizes[name] for name in pins), path_size_sha256=h.hexdigest())


def inventory(root, sizes, dirs, pins):
    diff = sizes.keys() ^ pins.keys()
    need(not diff, 'wrong file set: '+str(sorted(diff)))
    required = {p.as_posix() for name in pins for p in Path(name).parents if str(p) != '.'}
    need(dirs == required, 'wrong directory set: '+str(sorted(dirs ^ required)))
    for name, pin in pins.items():
        need(digest(root/name) == pin, 'changed bytes: '+name)
    return dict(directories=len(dirs), ntfs_stream_paths=len(sizes)+len(dirs)+1 if os.name == 'nt' else None,
                **summary(sizes, pins))


def compiler(w45):
    index = sealed(w45/'INDEX.json', INDEX)
    need(index['live_clearance'] is False and index['observed_gameplay'] is False, 'W45 scope')
    gpin = index['integrity']['generated/generated.json']
    gen = sealed(w45/'generated/generated.json', gpin)
    need(gen['inputs']['client'] == index['input_sha256'], 'image receipt')
    def eligible(name):
        return name.endswith(('.hpp', '.inc', '.cpp')) or name in ('tools/lift/CMakeLists.txt', 'sources.cmake')
    source = {n: p for n, p in index['source_snapshot'].items() if eligible(n)}
    generated = {'generated/'+n: p for n, p in gen['files'].items() if eligible(n)}
    for name, pin in source.items():
        need(digest(w45/'source'/name) == pin, 'W45 source: '+name)
    for name, pin in generated.items():
        need(digest(w45/name) == pin, 'W45 generated: '+name)
    need(source.keys().isdisjoint(generated) and len(source)+len(generated) == 408, 'compiler snapshot shape')
    return index, gen, source, generated


def cmake(root, pins):
    # Recognize the literal declarations in the pinned files, not a CMake interpreter.
    text = (root/'tools/lift/CMakeLists.txt').read_text('ascii')
    listing = (root/'generated/sources.cmake').read_text('ascii').splitlines()
    need(listing[0] == 'set(WHOLE_SOURCES' and listing[-1] == ')', 'WHOLE_SOURCES shape')
    units = []
    for line in listing[1:-1]:
        match = re.fullmatch(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/([a-z0-9_/]+\.cpp)"', line)
        need(match, 'generated CMake literal: '+line)
        units.append('generated/'+match[1])
    need('include("${CLIENT_SOURCE}/sources.cmake")' in text and 'review/' not in text,
         'client source list or review cut')
    direct = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', text)
    need(len(direct) == 1 and direct[0].split()[-1] == '${WHOLE_SOURCES}', 'client source declaration')
    whole = ['tools/lift/'+s for s in direct[0].split()[:-1]] + units
    cpp = {n for n in pins if n.endswith('.cpp')}
    tests = {n for n in cpp if n.startswith('tests/')}
    need(Counter(whole) == Counter(cpp-tests), 'wrong or duplicated client units')
    loops = re.findall(r'foreach\(case ([^)]+)\)(.*?)endforeach\(\)', text, re.S)
    cases, extra = {}, defaultdict(list)
    for words, block in loops:
        paths = re.findall(r'add_executable\(test_\$\{case\} "../../(tests/lift/[^\"]+)"([^)]*)\)', block)
        support = re.findall(r'target_sources\(test_\$\{case\} PRIVATE ([^)]+)\)', block)
        need(len(paths) + len(support) == 1, 'unexpected test loop')
        for label in words.split():
            if paths:
                pattern, local = paths[0]
                group = 'integer' if label == 'GprSse' else 'whole'
                path = pattern.replace('${group}', group).replace('${case}', label)
                need(label not in cases and 'add_test(NAME ${case} COMMAND test_${case})' in block, 'test label')
                includes = re.findall(r'"\$\{CMAKE_CURRENT_SOURCE_DIR\}/(\w+)"', block)
                cases[label] = path, ['tools/lift/'+v for v in includes]
                extra[label].extend(item.strip('"').replace('${case}', label) for item in local.split())
            else:
                extra[label].extend(support[0].split())
    for label, names in re.findall(r'target_sources\(test_(\w+) PRIVATE ([^)]+)\)', text):
        extra[label].extend(names.split())
    need(Counter(p for p, _ in cases.values()) == Counter(tests) and extra.keys() <= cases.keys(), 'test set')
    need('test_ByteControl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../../tests/lift/whole/synthetic"' in text,
         'synthetic holder')
    cases['ByteControl'][1].append('tests/lift/whole/synthetic')
    # Collect literal includes, then check each local reference in its own target context.
    local_refs, standard = defaultdict(list), Counter()
    directive = re.compile(rb'(?m)^[ \t]*#[ \t]*include\b([^\r\n]*)')
    for name in pins:
        if not name.endswith(('.cpp', '.hpp', '.inc')):
            continue
        for stmt in directive.findall((root/name).read_bytes()):
            token = stmt.decode('ascii').partition('//')[0].strip()
            if re.fullmatch(r'<[\w.]+>', token):
                standard[token] += 1
            else:
                need(re.fullmatch(r'"[a-zA-Z0-9_./]+"', token), 'nonliteral include: '+name+' '+token)
                local_refs[name].append(token[1:-1])
    def closure(starts, include_dirs):
        found = set()
        stack = list(starts)
        while stack:
            name = stack.pop()
            if name in found:
                continue
            need(name in pins, 'unlisted translation unit: '+name)
            found.add(name)
            paths = (posixpath.dirname(name), 'tools/lift', *include_dirs)
            for ref in local_refs.get(name, ()):
                hits = {posixpath.normpath(d+'/'+ref) for d in paths} & pins.keys()
                bindings[name+' -> '+ref].update(hits)
                need(len(hits) == 1, f'{name}: {ref} -> {hits}')
                stack.extend(hits)
        return found
    bindings = defaultdict(set)
    client = closure(whole, ['tools/lift/whole', 'generated'])
    synthetic = set()
    for label, (unit, dirs) in cases.items():
        synthetic.update(closure([unit, *('tools/lift/'+n for n in extra[label])], dirs))
    need(not any(n.startswith('tests/') for n in client) and not any(n.startswith('generated/') for n in synthetic),
         'wrong compiler cut')
    unused = sorted(pins.keys() - client - synthetic - {'tools/lift/CMakeLists.txt', 'generated/sources.cmake'})
    need(not unused, 'published but not referenced: '+str(unused))
    return dict(test_cases=len(cases), test_support_mentions=sum(map(len, extra.values())),
                context_bindings={k:sorted(v) for k, v in bindings.items() if len(v)>1},
                generated_units=len(units), client_units=len(whole), client_literal_closure=len(client),
                test_literal_closure=len(synthetic), shared=len(client & synthetic), no_literal_reference=unused,
                quoted_includes=sum(map(len, local_refs.values())), angle_includes=sum(standard.values()))


def table(path):
    with path.open('r', encoding='ascii') as f:
        fields = next(f).rstrip('\n').split('\t')
        for text in f:
            yield dict(zip(fields, text.rstrip('\n').split('\t'), strict=True))


class Projection:
    def __init__(self, fields):
        self.h = sha256()
        self.size = 0
        self.rows = -1
        self.emit(*fields.split())

    def emit(self, *values):
        data = ('\t'.join(map(str, values))+'\n').encode('ascii')
        self.h.update(data)
        self.size += len(data)
        self.rows += 1

    def report(self):
        return dict(bytes=self.size, rows=self.rows, sha256=self.h.hexdigest())


def additions(review, trial, catalog, index, owners):
    receipt = sealed(trial/'index.json', TRIAL)
    need(receipt['authorized'] is False and receipt['read_only'] is True and not receipt['held'] and
         receipt['catalog'] == BASE and receipt['targets'] == catalog['files']['targets.tsv'] and
         receipt['image'] == index['input_sha256'], 'trial authority or provenance')
    targets = [r['target'] for r in table(review/'targets.tsv') if r['status'] == 'unowned']
    ranges = receipt['ranges']
    need(len(targets) == len(set(targets)) == len(ranges) and set(targets) == ranges.keys(), 'unowned roots')
    packets = trial/'packets.jsonl'
    need(digest(packets) == receipt['packets'], 'trial packets')
    by_pc = {}
    with packets.open('rb') as src:
        for line in src:
            (pc, size, form, ops), _, _ = json.loads(line)
            need(pc not in by_pc, 'duplicate trial PC')
            by_pc[pc] = size, form, len(ops)
    need(len(by_pc) == receipt['rows'], 'trial rows')
    selected, totals, refusals = {}, defaultdict(Counter), Counter()
    for key, spans in ranges.items():
        for lo, end in spans:
            pc = lo
            while pc < end:
                size, form, count = by_pc.pop(pc)
                need(size > 0 and pc+size <= end, 'fragment coverage')
                selected[hex(pc).encode()] = key, str(size).encode(), form.encode(), str(count).encode()
                totals[key].update(rows=1, bytes=size, ops=count)
                pc += size
    need(not by_pc, 'unused trial rows')
    contacts = Projection('domain pc kind target ordinal')
    domain_counts = {}
    active = sha256(b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n')
    bands = sorted(n for n in catalog['files'] if n.startswith('bands/'))
    for domain in ('active', *DETACHED):
        before = contacts.rows
        kinds = Counter()
        tables = {}
        paths = bands if domain == 'active' else [domain+'/sites.tsv']
        if domain in ('active', 'mixed'):
            src = 'switches.tsv' if domain == 'active' else 'mixed/tables.tsv'
            tables = {r['pc'].encode(): r for r in table(review/src)}
            need(len(tables) == (2 if domain == 'active' else 4), 'table count')
        last, rows = -1, 0
        for path in paths:
            with (review/path).open('rb') as f:
                next(f)
                for line in f:
                    line = line.rstrip(b'\r\n')
                    if domain == 'active':
                        line = line.rsplit(b'\t', 1)[0]
                        active.update(line+b'\n')
                    pc, size, ops, owner, mnemonic, kind, target, reason = line.split(b'\t')
                    value = int(pc, 16)
                    need(value > last, 'site order: '+path)
                    last, rows = value, rows+1
                    if domain != 'active':
                        need(not owner, 'detached owner')
                    elif pc in selected:
                        key, width, form, count = selected.pop(pc)
                        need((size, mnemonic, ops) == (width, form, count) and not owner and
                             kind in (b'native', b'branch', b'ret', b'stop'), 'trial/active record drift')
                        totals[key][kind.decode()] += 1
                        if kind == b'stop':
                            refusals[mnemonic.decode()+' / '+reason.decode()] += 1
                    if target:
                        contacts.emit(domain, pc.decode(), kind.decode(), target.decode(), '')
                        kinds[kind.decode()] += 1
                    if pc in tables:
                        item = tables.pop(pc)
                        need(not target and kind == (b'switch' if domain == 'active' else b'stop'), 'table site')
                        mode = 'switch' if domain == 'active' else 'held-table'
                        for ordinal, dest in enumerate(item['targets'].split(',')):
                            contacts.emit(domain, item['pc'], mode, dest, ordinal)
                        contacts.emit(domain, item['pc'], mode, item['default'], 'default')
                        kinds[mode] += 2 + item['targets'].count(',')
        need(not tables, 'missing table sites')
        domain_counts[domain] = dict(sites=rows, contacts=contacts.rows-before, kinds=kinds)
        if domain != 'active':
            d = sealed(review/domain/'manifest.json', catalog['files'][domain+'/manifest.json'])
            need(d['linked'] is False and d['runtime_authority'] is False and d['rows'] == rows and
                 d['owners'] == owners, 'detached authority: '+domain)
            for name, pin in d['files'].items():
                need(catalog['files'][domain+'/'+name] == pin, 'detached manifest: '+name)
            domain_counts[domain]['detached_cpp'] = d['files']['review.cpp']
    need(active.hexdigest() == index['integrity']['generated/sites.tsv'] and not selected, 'W45 sites or coverage')
    orphans = Projection('entry ranges rows bytes ops native branch ret stops')
    unusual = {}
    for key in sorted(targets, key=lambda k: int(k, 16)):
        text = ';'.join(f'{lo:08x}-{end-1:08x}' for lo, end in ranges[key])
        values = [text, *(totals[key][k] for k in ('rows','bytes','ops','native','branch','ret','stop'))]
        orphans.emit(key, *values)
        if len(ranges[key]) != 1 or ranges[key][0][0] != int(key, 16):
            unusual[key] = values
    return ({'orphans.tsv': orphans.report(), 'contacts.tsv': contacts.report()}, domain_counts,
            sum(totals.values(), Counter()), refusals, unusual)


def delta(old, new, additions, reader):
    expected = dict(old['files'])
    query = new['files']['query.py']
    need(expected['query.py'] != query, 'unchanged reader')
    need(query == reader, 'different query source')
    expected['query.py'] = reader
    expected.update({name: item['sha256'] for name, item in additions.items()})
    need(json.dumps(new, sort_keys=True) == json.dumps(dict(old, files=expected), sort_keys=True), 'catalog delta')


def project(root, pin, compiler_pins, space, old=None, expected=None, reader=None):
    sizes, dirs = scan(root)
    need(ROOT in sizes and CAT in sizes, 'root manifest or catalog missing')
    catalog = sealed(root/CAT, pin)
    if old is not None:
        delta(old, catalog, expected, reader)
    need(catalog['source_manifest'] == MANIFEST and catalog['linked_index'] == INDEX and
         catalog['runtime_authority'] is False and catalog['observed_gameplay'] is False and
         catalog['scope'] == 'static-source-review', 'catalog scope')
    manifest = sealed(root/ROOT, MANIFEST)
    need(manifest['snapshot_index_sha256'] == INDEX and manifest['live_clearance'] is False and
         manifest['space'] == space and manifest['files'] == compiler_pins, 'compiler identity')
    review = {'review/'+n: v for n, v in catalog['files'].items()}
    pins = {**compiler_pins, ROOT: MANIFEST, CAT: pin, **review}
    info = inventory(root, sizes, dirs, pins)
    need(summary(sizes, compiler_pins)['bytes'] == 195402100, 'compiler bytes')
    need(len(pins) == (516 if old else 514), 'physical count')
    unchanged = {n:p for n, p in pins.items() if n not in (CAT, 'review/query.py', 'review/contacts.tsv', 'review/orphans.tsv')}
    info.update(review=summary(sizes, review), compiler=summary(sizes, compiler_pins),
                unchanged=summary(sizes, unchanged), catalog=pin, reader=review['review/query.py'])
    return catalog, info


def controls():
    results = []
    def reject(title, reason, fn, *args):
        try:
            fn(*args)
        except ValueError as exc:
            need(str(exc).startswith(reason), title+': unexpected failure '+str(exc))
            results.append(title)
        else:
            raise ValueError('accepted negative control: '+title)
    with TemporaryDirectory(dir=Path(__file__).parent) as tmp:
        root = Path(tmp)
        (root/'review').mkdir()
        payload = {ROOT:b'{}', CAT:b'{"files":{}}', 'review/old.tsv':b'a\tb\n', 'client.cpp':b'// synthetic\n'}
        for n, data in payload.items():
            (root/n).write_bytes(data)
        pins = {n:sha256(data).hexdigest() for n, data in payload.items()}
        def check():
            inventory(root, *scan(root), pins)
        check()
        (root/ROOT).unlink()
        reject('missing root manifest','wrong file set', check)
        (root/ROOT).write_bytes(payload[ROOT])
        (root/'review/old.tsv').write_bytes(b'a\tc\n')
        reject('same-size evidence drift','changed bytes', check)
        (root/'review/old.tsv').write_bytes(payload['review/old.tsv'])
        (root/'client.cpp').write_bytes(b'// other\n')
        reject('wrong compiler input','changed bytes', check)
        (root/'client.cpp').write_bytes(payload['client.cpp'])
        for name in ('review/extra.tsv', 'extra.cpp', 'build.exe', '.cache'):
            (root/name).touch()
            reject('unexpected '+name, 'wrong file set', check)
            (root/name).unlink()
        (root/'build').mkdir()
        reject('empty build directory','wrong directory set', check)
        (root/'build').rmdir()
        (root/'client.cpp').rename(root/'wrong.cpp')
        reject('renamed input', 'wrong file set', check)
        (root/'wrong.cpp').rename(root/'client.cpp')
        alias = root/'alias.cpp'
        alias.hardlink_to(root/'client.cpp')
        reject('byte-identical hardlink', 'not a standalone file', check)
        alias.unlink()
        if os.name == 'nt':
            stream = Path(str(root/'client.cpp')+':fixture')
            stream.write_bytes(b'synthetic')
            reject('unlisted named stream', 'unexpected stream', check)
            stream.unlink()
        reject('wrong external pin', 'pin:', sealed, root/CAT, pins[ROOT])
        dup = b'{"files":{},"files":{}}'
        (root/CAT).write_bytes(dup)
        reject('duplicate key', 'duplicate JSON key', sealed, root/CAT, sha256(dup).hexdigest())
        (root/CAT).write_bytes(payload[CAT])
        check()
    old = dict(files={'query.py':'old', 'held.tsv':'held'}, runtime_authority=False, schema=1)
    additions = {'orphans.tsv':dict(sha256='a'), 'contacts.tsv':dict(sha256='b')}
    keep = {'query.py':'new','held.tsv':'held','orphans.tsv':'a','contacts.tsv':'b'}
    new = dict(old, files=keep)
    delta(old, new, additions, 'new')
    reject('different query copy', 'different query source', delta, old, new, additions, 'other')
    for name, change in [('reader not replaced', {'query.py':'old'}), ('resealed held payload', {'held.tsv':'changed'}),
                         ('extra catalog payload', {'extra.tsv':'x'}), ('changed contacts', {'contacts.tsv':'x'}),
                         ('changed extents', {'orphans.tsv':'x'})]:
        reject(name, 'unchanged reader' if name == 'reader not replaced' else 'catalog delta', delta,
               old, dict(old, files=keep|change), additions, 'new')
    for key, value in [('schema', True), ('runtime_authority', True), ('extra', False)]:
        reject('changed '+key, 'catalog delta', delta, old, new|{key:value}, additions, 'new')
    return results


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, required=True)
    cli.add_argument('--baseline', type=Path, required=True)
    cli.add_argument('--baseline-sha', required=True)
    cli.add_argument('--trial', type=Path, required=True)
    cli.add_argument('--trial-sha', required=True)
    cli.add_argument('--post', type=Path)
    cli.add_argument('--post-sha')
    args = cli.parse_args()
    need((args.post is None) == (args.post_sha is None), 'post and post-sha must be supplied together')
    need(args.baseline_sha == BASE and args.trial_sha == TRIAL, 'wrong baseline or trial pin')
    result = dict(controls_rejected=controls(), snapshot=INDEX, source_manifest=MANIFEST, trial=TRIAL)
    index, gen, source, generated = compiler(args.root/'runs/sho-machine-fields-913311e')
    pins = source | generated
    result.update(source_files=len(source), generated_files=len(generated))
    catalog, result['baseline'] = project(args.baseline, BASE, pins, gen['space'])
    result['cmake'] = cmake(args.baseline, pins)
    need(result['cmake']['test_cases'] == index['tests']['synthetic_cpp'], 'test count')
    need(catalog['files']['functions.tsv'] == gen['files']['functions.tsv'], 'published function table')
    result['owners'] = dict(original=gen['inputs']['functions'], published=gen['files']['functions.tsv'])
    (result['expected'], result['domains'], result['orphan_totals'], result['refusals'],
     result['nonordinary']) = additions(args.baseline/'review', args.trial, catalog, index, gen['inputs']['functions'])
    reader = digest(args.root/'tools/lift/whole/query_source.py')
    files = dict(catalog['files'], **{'query.py': reader})
    files.update({n: rec['sha256'] for n, rec in result['expected'].items()})
    raw = (json.dumps(dict(catalog, files=files), sort_keys=True, indent=2)+'\n').encode('ascii')
    predicted = sha256(raw).hexdigest()
    result['predicted'] = dict(catalog=predicted, reader=reader, files=len(files)+len(pins)+2,
                               bytes=result['baseline']['unchanged']['bytes']+len(raw)+
                               (args.root/'tools/lift/whole/query_source.py').stat().st_size+
                               sum(rec['bytes'] for rec in result['expected'].values()))
    if args.post is not None:
        need(args.post_sha == predicted, 'not the exact independently predicted publication')
        _, result['post'] = project(args.post, args.post_sha, pins, gen['space'], catalog, result['expected'], reader)
        need(result['post']['unchanged'] == result['baseline']['unchanged'], 'unchanged partition')
    print(json.dumps(result, sort_keys=True, indent=2))


if __name__ == '__main__':
    main()
