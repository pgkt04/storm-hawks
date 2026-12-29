"""W47 static publication verifier. Read-only; never imports or runs project files."""
import argparse
from collections import Counter
import hashlib
import json
import os
from pathlib import Path
import re
import stat
import sys


W45 = 'runs/sho-machine-fields-913311e'
W42 = 'runs/sho-gap-methods-913311e'
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
CATALOG = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
SITES = '50afa59df0828cb3e28829b9f4a0720a8f43682e48beec0584f023c84229320d'
COMPILER = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
PREVIOUS = '33c9b150f3cf0bb2c68cb4b6af9a40d6635750dea912327788038e51d9adcd23'
DETACHED = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c',
                'detached-source-only', set()),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e',
                'detached-helpers-only', {'origins.tsv'}),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1',
              'detached-mixed-only', {'provenance.tsv', 'tables.tsv'}),
}
COPIES = {
    'constructors.tsv': (W45 + '/checks/constructors.tsv', '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'),
    'labels.tsv': ('runs/sho-source-labels-913311e/labels.tsv', '18d5680012ec984fce3bee8ea6e88056d14af619cc3fbbce7a43d1d520a48e27'),
    'refs.tsv': ('runs/sho-source-labels-913311e/refs.tsv', '5b5c969e4b1a0d89600544903b4471f695bf1e16907e565018e722033d647b73'),
    'uses.tsv': ('runs/sho-wave1-913311e/output/ApiReach/sites.tsv', 'b313d0ca620b4f226c654c17243918afa2a086c8b17c49c24713626db5195627'),
}
CATALOG_FIELDS = dict(schema=1, scope='static-source-review', linked_index=INDEX,
                      source_manifest=COMPILER, runtime_authority=False, observed_gameplay=False)
SHA = re.compile('[0-9a-f]{64}')


class Denied(ValueError):
    pass


def require(ok, rule, path=''):
    if not ok:
        raise Denied(rule, str(path))


def unique(items):
    obj = dict(items)
    require(len(obj) == len(items), 'duplicate-key')
    return obj


def decode(data):
    return json.loads(data.decode('utf-8'), object_pairs_hook=unique)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def bind(actual, expected, path):
    require(actual == expected, 'digest', path)


def mode(directory, bits, attrs, links, path):
    require(not attrs & stat.FILE_ATTRIBUTE_REPARSE_POINT and not stat.S_ISLNK(bits), 'alias', path)
    if directory:
        require(stat.S_ISDIR(bits), 'directory', path)
    else:
        require(stat.S_ISREG(bits), 'regular', path)
        require(links == 1, 'hardlink', path)


def check_path(path, directory):
    s = path.lstat()
    mode(directory, s.st_mode, getattr(s, 'st_file_attributes', 0), s.st_nlink, path)
    return s


def root_path(path):
    require('..' not in path.parts, 'parent-path', path)
    path = path.absolute()
    for parent in reversed(path.parents):
        check_path(parent, True)
    check_path(path, True)
    return path


def same_names(actual, allowed):
    diff = set(actual) ^ set(allowed)
    require(not diff, 'path-set', min(diff) if diff else '')


def exact_tree(base, names):
    # The allowlist drives descent, never an untrusted catalog or an unexpected entry.
    children = {}
    for name in names:
        node = children
        for part in name.split('/'):
            node = node.setdefault(part, {})

    def walk(folder, expected):
        same_names(os.listdir(folder), expected)
        for name, nested in expected.items():
            path = folder / name
            check_path(path, bool(nested))
            if nested:
                walk(path, nested)

    walk(base, children)


def receipt(path, expected, retain=False):
    size = check_path(path, False).st_size
    with path.open('rb') as stream:
        if retain:
            data = stream.read()
            actual = digest(data)
        else:
            data = None
            actual = hashlib.file_digest(stream, 'sha256').hexdigest()
    bind(actual, expected, path)
    return size, data


def group(items):
    ledger = hashlib.sha256()
    for name in sorted(items):
        ledger.update(f'{name}\t{items[name][0]}\n'.encode('ascii'))
    return dict(count=len(items), bytes=sum(row[1] for row in items.values()), digest=ledger.hexdigest())


class Inputs:
    def __init__(self, root):
        self.root = root
        self.dirs = {root}
        self.records = {}

    def directory(self, path):
        if path not in self.dirs:
            self.directory(path.parent)
            check_path(path, True)
            self.dirs.add(path)

    def read(self, name, expected, *, retain=False):
        path = self.root / name
        self.directory(path.parent)
        size, data = receipt(path, expected, retain)
        self.records[name] = expected, size
        return data

    def obj(self, name, expected):
        return decode(self.read(name, expected, retain=True))


def cmake_closure(generated, build, compiler):
    lines = generated.decode('ascii').splitlines()
    require(lines[0] == 'set(WHOLE_SOURCES' and lines[-1] == ')', 'cmake-list')
    units = set()
    for line in lines[1:-1]:
        m = re.fullmatch(r'  "\$\{CMAKE_CURRENT_LIST_DIR\}/([a-z0-9_/]+\.cpp)"', line)
        require(m, 'cmake-unit', line)
        units.add('generated/' + m[1])
    require(len(units) == len(lines) - 2, 'cmake-duplicate')
    same_names(units, (k for k in compiler if k.startswith('generated/') and k.endswith('.cpp')))
    text = build.decode('ascii')
    require('include("${CLIENT_SOURCE}/sources.cmake")' in text and
            'review/' not in text and not re.search(r'\bGLOB(?:_RECURSE)?\b', text), 'cmake-boundary')
    targets = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', text)
    require(len(targets) == 1, 'cmake-target')
    paths = targets[0].split()
    require(paths[-1] == '${WHOLE_SOURCES}', 'cmake-generated')
    host = ['tools/lift/' + name for name in paths[:-1]]
    same_names(host, (k for k in compiler if k.startswith('tools/') and k.endswith('.cpp')))
    require(len(host) == len(set(host)), 'cmake-duplicate')
    return dict(generated=len(units), host=len(host), active=len(host) + len(units),
                synthetic=sum(k.startswith('tests/') and k.endswith('.cpp') for k in compiler))


def compiler_inputs(inputs, index, generated):
    manifest = inputs.obj('runs/sho-native-fields-913311e/source-manifest.json', COMPILER)
    require(manifest['snapshot_index_sha256'] == INDEX and manifest['live_clearance'] is False and
            manifest['space'] == generated['space'], 'compiler-parent')
    pins = {k: v for k, v in index['source_snapshot'].items()
            if k.endswith(('.cpp', '.hpp', '.inc')) or k == 'tools/lift/CMakeLists.txt'}
    pins.update({'generated/' + k: v for k, v in generated['files'].items()
                 if k.endswith(('.cpp', '.hpp')) or k == 'sources.cmake'})
    require(pins == manifest['files'], 'compiler-closure')
    build = {}
    inventory = {}
    for name, pin in pins.items():
        source = W45 + ('/' if name.startswith('generated/') else '/source/') + name
        keep = name.endswith(('CMakeLists.txt', '.cmake'))
        data = inputs.read(source, pin, retain=keep)
        if keep:
            build[name] = data
        inventory[name] = inputs.records[source]
    require(len(inventory) == 408 and sum(v[1] for v in inventory.values()) == 195402100, 'compiler-size')
    cpp = cmake_closure(build['generated/sources.cmake'], build['tools/lift/CMakeLists.txt'], inventory)
    require(cpp['synthetic'] == index['tests']['synthetic_cpp'], 'fixture-count')
    return inventory, cpp


def detached_inputs(inputs, owners, image):
    mappings = {}
    detail = {}
    manifests = {}
    for role, (group_name, pin, scope, extra) in DETACHED.items():
        folder = f'runs/sho-{group_name}-913311e'
        base = folder + '/sources/'
        obj = manifests[role] = inputs.obj(base + 'manifest.json', pin)
        require(obj['schema'] == 1 and obj['scope'] == scope and obj['linked'] is False and
                obj['runtime_authority'] is False and obj['predecessor_index'] == PREVIOUS and
                obj['owners'] == owners, 'detached-authority', role)
        same_names(obj['files'], {'locations.tsv', 'review.cpp', 'sites.tsv'} | extra)
        names = {'manifest.json': pin, **obj['files']}
        exact_tree(inputs.root / base, names)
        inputs.read(folder + '/inspection.tsv', obj['roster'])
        for name, sha in names.items():
            if name != 'manifest.json':
                inputs.read(base + name, sha)
            mappings[role + '/' + name] = inputs.records[base + name]
        detail[role] = dict(entries=obj['entries'], rows=obj['rows'], stops=obj['kinds']['stop'],
                            bytes=sum(inputs.records[base + name][1] for name in names),
                            linked=obj['linked'], runtime_authority=obj['runtime_authority'])
    require(manifests['helpers']['parent_manifest'] == DETACHED['methods'][1], 'helper-parent')
    # Methods/helpers pin packet bytes. Mixed pins four trial indexes, each pinning its packet.
    helpers = 'runs/sho-motion-helpers-913311e/'
    for stage in ('trial', 'second'):
        inputs.read(helpers + stage + '/packets.jsonl', manifests['helpers'][stage])
    mixed = 'runs/sho-mixed-tails-913311e/'
    origins = [(W42 + '/trial/', W42 + '/seeds.tsv'), (mixed + 'trial/', mixed + 'seeds.tsv'),
               (mixed + 'second/', mixed + 'secondary.tsv'), (mixed + 'last/', mixed + 'last.tsv')]
    for (path, seeds), sha in zip(origins, manifests['mixed']['trials'], strict=True):
        trial = inputs.obj(path + 'index.json', sha)
        require(trial['authorized'] is False and trial['rollback_verified'] is True and
                trial['image'] == image, 'trial-authority', path)
        if path.startswith(W42 + '/'):
            require(trial['packets'] == manifests['methods']['trial'], 'method-trial')
        inputs.read(seeds, trial['seeds'])
        inputs.read(path + 'packets.jsonl', trial['packets'])
    return mappings, detail


def pre(inputs, args):
    require((args.baseline_sha, args.baseline_catalog_sha, args.baseline_index_sha) ==
            (SITES, CATALOG, INDEX), 'baseline-pins')
    base = W45 + '/generated/'
    require((inputs.root / args.baseline).as_posix() == (inputs.root / base).as_posix(), 'baseline-path')
    index = inputs.obj(W45 + '/INDEX.json', INDEX)
    generated = inputs.obj(base + 'generated.json', CATALOG)
    require(index['integrity']['generated/generated.json'] == CATALOG and
            index['integrity']['generated/sites.tsv'] == generated['files']['sites.tsv'] == SITES, 'index-chain')
    inputs.read(base + 'sites.tsv', SITES)
    old = inputs.obj(W42 + '/INDEX.json', PREVIOUS)
    for original in (old, index):
        require(original['live_clearance'] is False and original['observed_gameplay'] is False and
                original['export'] == W42 + '/export' and original['input_sha256'] == generated['inputs']['client'],
                'snapshot-authority')
    prior = inputs.obj(W42 + '/generated/generated.json', old['integrity']['generated/generated.json'])
    owners = generated['inputs']['functions']
    require(prior['inputs']['functions'] == owners, 'owners-parent')
    inputs.read(W42 + '/export/functions.tsv', owners)
    compiler, cpp = compiler_inputs(inputs, index, generated)
    copies, detail = detached_inputs(inputs, owners, index['input_sha256'])
    direct = dict(COPIES)
    for name in ('functions.tsv', 'gaps.tsv', 'services.tsv', 'switches.tsv'):
        pin = generated['files'][name]
        require(index['integrity'].get('generated/' + name, pin) == pin, 'source-receipt', name)
        direct[name] = base + name, pin
    for name in ('startup.json', 'cold.json', 'constructors.json'):
        direct[name] = W45 + '/checks/' + name, index['integrity']['checks/' + name]
    for name, (source, sha) in direct.items():
        inputs.read(source, sha)
        copies[name] = inputs.records[source]
    bands = sorted(k[:-4] + '.tsv' for k in generated['files'] if k.startswith('bands/') and k.endswith('.cpp'))
    require(len(bands) == index['source_audit']['export']['bands'], 'band-count')
    return compiler, copies, bands, dict(cpp=cpp, detached=detail, owners_sha=owners)


def catalog(data, pin, fixed, projections):
    bind(digest(data), pin, 'review/catalog.json')
    obj = decode(data)
    require(type(obj) is dict and type(obj.get('files')) is dict, 'catalog-object')
    files = obj.pop('files')
    require(obj == CATALOG_FIELDS and type(obj['schema']) is int and obj['runtime_authority'] is False
            and obj['observed_gameplay'] is False, 'catalog-authority')
    same_names(files, set(fixed) | set(projections))
    for name, sha in files.items():
        require(type(sha) is str and SHA.fullmatch(sha), 'catalog-sha', name)
        if name in fixed:
            bind(sha, fixed[name], name)
    return files


SITE_HEADER = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
LINE_SUFFIX = re.compile(rb'\t[1-9][0-9]*\n')


def undo_projection(name, data):
    header = SITE_HEADER[:-1] + b'\tline\n'
    require(data.startswith(header) and data.endswith(b'\n'), 'band-header', name)
    rows, count = LINE_SUFFIX.subn(b'\n', data[len(header):])
    require(count and rows.count(b'\n') == count, 'band-lines', name)
    prefix = b'0x' + name.split('/')[1][2:4].encode('ascii')
    require(rows.startswith(prefix) and rows.count(b'\n' + prefix) == count - 1, 'band-identity', name)
    return rows, count


def project_names(compiler, copies, bands):
    review = set(copies) | set(bands) | {'query.py', 'targets.tsv', 'kernels.tsv', 'catalog.json'}
    return set(compiler) | {'source-manifest.json'} | {'review/' + name for name in review}


def post(project, trusted, sha, compiler, copies, bands):
    project = root_path(project)
    fixed = {key: row[0] for key, row in copies.items()}
    fixed['query.py'] = trusted
    projections = set(bands) | {'targets.tsv', 'kernels.tsv'}
    expected = project_names(compiler, copies, bands)
    exact_tree(project, expected)
    receipt(project / 'source-manifest.json', COMPILER)
    review = project / 'review'
    raw = (review / 'catalog.json').read_bytes()
    files = catalog(raw, sha, fixed, projections)
    for name, (pin, _) in compiler.items():
        receipt(project / name, pin)
    records = {'catalog.json': (sha, len(raw))}
    original = hashlib.sha256(SITE_HEADER)
    nrows = 0
    for name in sorted(files):
        size, data = receipt(review / name, files[name], name in projections)
        records[name] = files[name], size
        if name.startswith('bands/'):
            rows, count = undo_projection(name, data)
            original.update(rows)
            nrows += count
        elif name in projections:
            head, count = ((b'target\tstatus\towner\tactive\tmethods\thelpers\tmixed\n', 1843)
                           if name == 'targets.tsv' else (b'domain\tsymbol\tpath\tline\tend\n', 8532))
            require(data.startswith(head) and data.endswith(b'\n') and data.isascii() and b'\r' not in data and
                    data.count(b'\n') == count + 1, 'projection-shape', name)
    bind(original.hexdigest(), SITES, 'reassembled sites.tsv')
    return dict(catalog_sha=sha, source_manifest=COMPILER, review=group(records), catalog_entries=len(files),
                files=len(expected), query_sha=trusted, reassembled_sites_sha=original.hexdigest(), rows=nrows)


def controls():
    # Independent toy records. Re-pin altered catalogs to exercise rules beyond stale hashes.
    fixed = {'toy.tsv': digest(b'1\n')}
    projections = {'named.tsv'}
    files = dict(fixed, **{'named.tsv': digest(b'2\n')})
    def wire(payload=files, **changes):
        return json.dumps({**CATALOG_FIELDS, 'files': payload, **changes}).encode()
    def check(data):
        return catalog(data, digest(data), fixed, projections)
    good = wire()
    require(check(good) == files, 'control-positive')
    out = {}
    def denied(name, reason, fn, *args):
        try:
            fn(*args)
        except Denied as exc:
            require(exc.args[0] == reason, 'control-misdiagnosed', name)
            out[name] = reason
        else:
            raise Denied('control-accepted', name)
    denied('stale_external_pin', 'digest', catalog, good + b' ', digest(good), fixed, projections)
    denied('repinned_changed_copy', 'digest', check, wire({**files, 'toy.tsv': digest(b'3\n')}))
    denied('stale_physical_bytes', 'digest', bind, digest(b'new'), digest(b'old'), 'toy.cpp')
    denied('duplicate_key', 'duplicate-key', check, b'{"schema":1,' + good[1:])
    names = project_names({'toy.cpp'}, fixed, {'bands/00100000.tsv'})
    denied('missing_root_manifest', 'path-set', same_names, names - {'source-manifest.json'}, names)
    denied('stale_root_manifest', 'digest', bind, digest(b'other manifest'), COMPILER, 'source-manifest.json')
    denied('manifest_in_review', 'path-set', same_names, names | {'review/source-manifest.json'}, names)
    for field, value in [('schema', True), ('linked_index', digest(b'old')), ('source_manifest', digest(b'old')),
                         ('observed_gameplay', 0), ('runtime_authority', True), ('live_clearance', False)]:
        denied(field, 'catalog-authority', check, wire(**{field: value}))
    for path in ('../toy.tsv', 'TOY.tsv', 'helper\\toy.tsv', 'catalog.json', '/absolute', 'toy.tsv:stream'):
        denied('catalog_' + path, 'path-set', check, wire({**files, path: fixed['toy.tsv']}))
    denied('missing_projection', 'path-set', check, wire(fixed))
    denied('invalid_digest', 'catalog-sha', check, wire({**files, 'named.tsv': 'a'}))
    for name in ('CMakeLists.txt', 'launch.cmd', '__pycache__', 'empty', 'unlisted.exe'):
        denied('extra_' + name, 'path-set', same_names, {'toy.cpp', name}, {'toy.cpp'})
    denied('directory_redirect', 'alias', mode, True, stat.S_IFDIR, stat.FILE_ATTRIBUTE_REPARSE_POINT, 1, 'review')
    denied('symlink', 'alias', mode, False, stat.S_IFLNK, 0, 1, 'toy')
    denied('external_hardlink', 'hardlink', mode, False, stat.S_IFREG, 0, 2, 'toy')
    denied('special_file', 'regular', mode, False, stat.S_IFIFO, 0, 1, 'toy')
    unit = b'set(WHOLE_SOURCES\n  "${CMAKE_CURRENT_LIST_DIR}/toy.cpp"\n)'
    build = b'include("${CLIENT_SOURCE}/sources.cmake")\nadd_executable(skyrace-offline main.cpp ${WHOLE_SOURCES})'
    allow = {'generated/toy.cpp', 'tools/lift/main.cpp'}
    cmake_closure(unit, build, allow)
    denied('detached_link', 'cmake-boundary', cmake_closure, unit, build + b'\ninclude(review/sources.cmake)', allow)
    denied('glob', 'cmake-boundary', cmake_closure, unit, build + b'\nfile(GLOB_RECURSE inputs *)', allow)
    denied('substituted_unit', 'path-set', cmake_closure, unit.replace(b'toy.cpp', b'other.cpp'), build, allow)
    sample = SITE_HEADER[:-1] + b'\tline\n0x101111\t1\t0\t\ttoy\tdata\t\t\t23\n'
    band = 'bands/00100000.tsv'
    require(undo_projection(band, sample)[0] == b'0x101111\t1\t0\t\ttoy\tdata\t\t\n', 'projection-positive')
    denied('line_zero', 'band-lines', undo_projection, band, sample.replace(b'23\n', b'0\n'))
    denied('wrong_band', 'band-identity', undo_projection, band, sample.replace(b'0x10', b'0x11'))
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ('root', 'baseline', 'baseline-sha', 'baseline-catalog-sha', 'baseline-index-sha'):
        parser.add_argument('--' + name, required=True)
    parser.add_argument('--post')
    parser.add_argument('--post-sha')
    parser.add_argument('--inventory', action='store_true', help='include path -> [SHA256, size] evidence')
    args = parser.parse_args()
    require((args.post is None) == (args.post_sha is None), 'post-pin-pair')
    inputs = Inputs(root_path(Path(args.root)))
    compiler, copies, bands, facts = pre(inputs, args)
    report = dict(scope='private-static-inventory', runtime_authority=False, observed_gameplay=False,
                  compiler=group(compiler), immutable_review=group(copies), receipts=group(inputs.records),
                  source_manifest=COMPILER, expected_files=len(project_names(compiler, copies, bands)),
                  controls=controls(), **facts)
    if args.inventory:
        report['inventory'] = dict(compiler=compiler, immutable_review=copies, receipts=inputs.records)
    if args.post is not None:
        require(SHA.fullmatch(args.post_sha), 'post-pin')
        query = inputs.root / 'tools/lift/whole/query_source.py'
        inputs.directory(query.parent)
        check_path(query, False)
        report['post'] = post(inputs.root / args.post, digest(query.read_bytes()), args.post_sha, compiler, copies, bands)
    print(json.dumps(report, sort_keys=True, indent=2))


if __name__ == '__main__':
    try:
        main()
    except (Denied, OSError, ValueError, KeyError, TypeError) as exc:
        print(json.dumps({'denied': str(exc)}), file=sys.stderr)
        sys.exit(1)
