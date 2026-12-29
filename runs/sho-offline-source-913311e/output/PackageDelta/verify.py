"""Offline package identity: pinned metadata, literal filenames and bytes only."""
import argparse
from collections import Counter, defaultdict
from hashlib import file_digest, sha256
import json
from pathlib import Path
import re
import stat
from tempfile import TemporaryDirectory


INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
GEN = 'ce5f5b0ce3ccc0e6afb40fa2515c1b25dec194f6c65b27e3144f2a42da5dcc01'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
PRIOR = '8ecde7830d5c7b319ad4a191b42809d14646f779f936ea81207f24bc3b601da2'
FINAL = '382afc76b53d38a94123154d26bb0b9f456c97423236d80ae2dd58f3963ceca5'
QUERY = '4ab0ad336bf54d5d096684e8794996d6627075a0f6709bd2c94594be6e01fa14'
REMAPS = '5571f8b9f208e70e364009ec00a79d897476a0a7990c2c3e0551b7bf548188dc'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FRONTIERS = '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88'
CAT = 'review/catalog.json'
SRC = 'source-manifest.json'
READER = 'tools/lift/whole/query_source.py'
CMAKE = 'tools/lift/CMakeLists.txt'
UNITS = ([f'bands/{n:04x}0000.cpp' for n in range(0x40, 0x8b)] + ['program.cpp'] +
         [f'operations/{n:x}.cpp' for n in range(16)] + ['image_data.cpp'])
HEADERS = {'vfs_bootstrap_catalog.hpp', 'guest_command.hpp', 'observed_header_fields.hpp'}
DIRECT = ['whole/' + n + '.cpp' for n in ('main', 'program', 'image', 'loader', 'local_input', 'service')]


def require(condition, reason):
    if not condition:
        raise ValueError(reason)


def node(path, directory=False, single=False):
    info = path.lstat()
    require(not (getattr(info, 'st_file_attributes', 0) & stat.FILE_ATTRIBUTE_REPARSE_POINT), f'linked: {path}')
    require((stat.S_ISDIR if directory else stat.S_ISREG)(info.st_mode), f'wrong type: {path}')
    require(not single or info.st_nlink == 1, f'non-private file: {path}')
    return info.st_size


def local(root, name, directory=False):
    path = root / name
    rel = path.relative_to(root)
    require('..' not in rel.parts, f'nonlocal: {name}')
    here = root
    for part in rel.parts[:-1]:
        here /= part
        node(here, directory=True)
    node(path, directory=directory)
    return path


def digest(path):
    with path.open('rb') as f:
        return file_digest(f, 'sha256').hexdigest()


def checked(root, name, expected):
    raw = local(root, name).read_bytes()
    require(sha256(raw).hexdigest() == expected, f'wrong bytes: {name}')
    return raw


def files(root, pins):
    total = 0
    for name, pin in pins.items():
        path = local(root, name)
        require(digest(path) == pin, f'wrong bytes: {name}')
        total += path.stat().st_size
    return total


def exact_tree(root, pins):
    # Descend only into allowlisted directories, including on case-insensitive filesystems.
    members = defaultdict(set)
    for name in pins:
        directory = ''
        for component in name.split('/'):
            members[directory].add(component)
            directory = (directory + '/' + component).lstrip('/')
    sizes = {}
    for directory, expected in members.items():
        parent = root / directory
        node(parent, directory=True)
        actual = {p.name for p in parent.iterdir()}
        require(actual == expected, f'{parent}: unexpected or missing {sorted(actual ^ expected)}')
        for component in expected:
            name = f'{directory}/{component}' if directory else component
            if name in pins:
                path = parent / component
                sizes[name] = node(path, single=True)
                require(digest(path) == pins[name], f'package bytes: {name}')
    require(sizes.keys() == pins.keys(), 'incomplete inventory')
    return sizes


def catalog_bytes(payload):
    record = dict(files=payload, schema=1, linked_index=INDEX, source_manifest=MANIFEST,
                  observed_gameplay=False, runtime_authority=False, scope='static-source-review')
    return (json.dumps(record, sort_keys=True, indent=2) + '\n').encode('ascii')


def overlay(old, query):
    require(query != old['query.py'] and 'remaps.tsv' not in old, 'expected a new reader and new table')
    return old | {'query.py': query, 'remaps.tsv': REMAPS}


def project_pins(source, payload, catalog_pin):
    require(sha256(catalog_bytes(payload)).hexdigest() == catalog_pin, 'catalog differs from exact allowed delta')
    return source | {SRC: MANIFEST, CAT: catalog_pin} | {'review/' + k: v for k, v in payload.items()}


def delta(old, new):
    require(new.keys() - old.keys() == {'review/remaps.tsv'} and old.keys() <= new.keys(), 'project paths changed')
    replaced = sorted(k for k in old if old[k] != new[k])
    require(replaced == [CAT, 'review/query.py'], f'replacements: {replaced}')
    return {'unchanged': len(old) - len(replaced), 'replaced': replaced, 'added': ['review/remaps.tsv']}


def linkage(snapshot, index, native):
    src = snapshot / 'source'
    cmake = checked(src, CMAKE, native[CMAKE]).decode('ascii')
    target = re.findall(r'add_executable\(skyrace-offline\s+([^)]*)\)', cmake)
    require(len(target) == 1 and target[0].split() == DIRECT + ['${WHOLE_SOURCES}'], 'native units')
    require('if(CLIENT_SOURCE)\n    include("${CLIENT_SOURCE}/sources.cmake")' in cmake and
            'target_link_libraries(skyrace-offline PRIVATE lift)' in cmake and
            'target_compile_features(lift INTERFACE cxx_std_20)' in cmake and 'review/' not in cmake,
            'unexpected private target')
    names = {'tools/lift/' + x for x in DIRECT}
    require(names == {x for x in native if x.startswith('tools/') and x.endswith('.cpp')}, 'native closure')
    listing = 'set(WHOLE_SOURCES\n' + ''.join('  "${CMAKE_CURRENT_LIST_DIR}/' + x + '"\n' for x in UNITS) + ')\n'
    require((snapshot / 'generated/sources.cmake').read_bytes() == listing.encode('ascii'), 'generated units')
    tests = {Path(x).stem for x in native if x.startswith('tests/') and x.endswith('.cpp')}
    require(len(tests) == index['tests']['synthetic_cpp'] == 172, 'test source count')

    def receipt(name):
        return checked(snapshot, name, index['integrity'][name])

    log = receipt('checks/build.log').decode('utf-8')
    objects = re.findall(r'Building CXX object CMakeFiles/skyrace-offline\.dir/(.+?)\.obj\r?$', log, re.M)
    built = [x if x.startswith('whole/') else x.partition('/runs/sho-machine-fields-913311e/generated/')[2]
             for x in objects]
    require(Counter(built) == Counter(DIRECT + UNITS), 'prior object list')
    links = re.findall(r'Linking CXX executable (\w[\w-]*)\.exe\r?$', log, re.M)
    require(Counter(links) == Counter(tests | {'skyrace-offline'}), 'prior target closure')
    passed = re.findall(rb'Test\s+#\d+: (\w+) .* Passed\s+', receipt('checks/ctest.log'))
    require(Counter('test_' + name.decode('ascii') for name in passed) == Counter(tests), 'prior CTest set')
    link = json.loads(receipt('checks/link.json'))
    machine = json.loads(receipt('checks/post-machine-link.json'))
    policy = 'tools/lift/whole/host_imports.json'
    allowed = json.loads(checked(src, policy, index['source_snapshot'][policy]))
    program = index['program']
    require(link == index['link'] and allowed == link['imports'] and machine['permission'] is False and
            machine['exe_sha256'] == link['sha256'] and
            machine['map_sha256'] == index['integrity']['build/skyrace-offline.map'] and
            machine['host_imports'] == sum(map(len, allowed.values())) and
            link['operation_bodies'] == program['instruction_bodies'] and
            all(link[k] == program[k] for k in ('entry', 'functions', 'blocks')), 'prior link receipt')
    return dict(native_units=len(DIRECT), generated_units=len(UNITS), prior_objects=len(objects),
                prior_synthetic_tests=len(tests), prior_link_sha256=link['sha256'], prior_map_sha256=machine['map_sha256'],
                import_names=machine['host_imports'], entry=link['entry'], functions=link['functions'],
                blocks=link['blocks'], operations=link['operation_bodies'], stops=program['kinds']['stop'],
                switches=program['kinds']['switch'], live_clearance=False, observed_gameplay=False)


def snapshot_inputs(root, snapshot):
    index = json.loads(checked(snapshot, 'INDEX.json', INDEX))
    require(index['integrity']['generated/generated.json'] == GEN, 'generated pin')
    generated = json.loads(checked(snapshot, 'generated/generated.json', GEN))
    inputs, outputs = generated['inputs'], generated['files']
    prior = index['source_snapshot']
    native = {k: v for k, v in prior.items() if k == CMAKE or k.lower().endswith(('.cpp', '.hpp', '.inc'))}
    selected = set(UNITS) | HEADERS | {'sources.cmake'}
    require(set(k for k in outputs if k.lower().endswith(('.cpp', '.hpp', '.inc', '.cmake'))) == selected,
            'generated allowlist')
    source = native | {'generated/' + k: outputs[k] for k in selected}
    require(len(native) == 311 and len(source) == 408 and len(outputs) == 106, 'source counts')
    require(index['input_sha256'] == inputs['client'] == IMAGE and index['live_clearance'] is False and
            index['observed_gameplay'] is False and index['source_audit']['ok'] is True and
            index['source_audit']['kinds'] == index['program']['kinds'] and
            index['program']['listing'] == inputs['listing'], 'offline boundary')
    compiler = inputs['compiler']
    tools = {k: v for k, v in compiler.items() if k.startswith('tools/')}
    require(len(compiler) == 121 and len(tools) == 75 and all(prior[k] == v for k, v in tools.items()),
            'compiler tools not pinned by snapshot')
    require(all(k.startswith(('tools/', 'runs/sho-')) for k in compiler), 'compiler scope')
    compiler_bytes = files(root, compiler)
    require(compiler_bytes == 2954881, 'compiler total')
    policy = {'tools/offline/checkpoints.tsv': inputs['policy'],
              'tools/lift/whole/host_imports.json': prior['tools/lift/whole/host_imports.json']}
    require(inputs['policy'] == prior['tools/offline/checkpoints.tsv'], 'checkpoint policy')
    seeds = {'Storm Hawks Sky Race/dev/game/sho.exe': inputs['client'],
             index['export'] + '/functions.tsv': inputs['functions'],
             index['export'] + '/indexed/sho.text.jsonl.gz': inputs['listing'],
             'tools/offline/checkpoints.tsv': inputs['policy']}
    files(root, policy | seeds)
    files(root, native)
    files(snapshot / 'source', prior)
    files(snapshot / 'generated', outputs)
    result = dict(index=INDEX, generated=GEN, seeds=seeds, snapshot_source_files=len(prior), generated_files=len(outputs),
                  compiler_files=len(compiler), compiler_tools=len(tools), compiler_run_data=len(compiler)-len(tools),
                  compiler_bytes=compiler_bytes, compiler_pinset_sha256=sha256(json.dumps(compiler, sort_keys=True,
                  separators=(',', ':')).encode()).hexdigest(), native_inputs=len(native), generated_inputs=len(selected),
                  linkage=linkage(snapshot, index, native))
    return source, compiler, result, index, generated


def prior_project(root, baseline, source, index, generated):
    manifest = json.loads(checked(baseline, SRC, MANIFEST))
    require(manifest['snapshot_index_sha256'] == INDEX and manifest['files'] == source and
            manifest['space'] == generated['space'] and manifest['live_clearance'] is False, 'source manifest')
    payload = json.loads(checked(baseline, CAT, PRIOR))['files']
    require(len(payload) == 107 and payload['query.py'] == QUERY and payload['frontiers.json'] == FRONTIERS,
            'W49 review identity')
    for name in ('functions.tsv', 'gaps.tsv', 'services.tsv', 'switches.tsv'):
        require(payload[name] == generated['files'][name], 'review vs generated: ' + name)
    for name in ('startup.json', 'cold.json', 'constructors.json'):
        require(payload[name] == index['integrity']['checks/' + name], 'review vs signed: ' + name)
    pins = project_pins(source, payload, PRIOR)
    sizes = exact_tree(baseline, pins)
    require(len(sizes) == 517 and sum(sizes[k] for k in source) == 195402100, 'W49 project totals')
    checked(root, 'runs/sho-offline-review-913311e/tooling/' + READER, QUERY)
    held = {}
    for group in ('methods', 'helpers', 'mixed'):
        path = group + '/manifest.json'
        record = json.loads(checked(baseline / 'review', path, payload[path]))
        members = {k.split('/', 1)[1]: v for k, v in payload.items() if k.startswith(group + '/') and k != path}
        require(record['runtime_authority'] is False and record['linked'] is False and
                record['owners'] == generated['inputs']['functions'] and record['files'] == members, path)
        held[group] = {k: record[k] for k in ('entries', 'rows', 'kernels', 'stops', 'linked', 'runtime_authority')}
    return pins, sizes, payload, held


def boundary(baseline, index, payload):
    def record(name):
        return json.loads(checked(baseline / 'review', name, payload[name]))

    ctor = record('constructors.json')
    startup = record('startup.json')
    named = record('frontiers.json')
    require(ctor['authorized'] is False and ctor['image'] == IMAGE and
            ctor['sites_sha256'] == index['integrity']['generated/sites.tsv'], 'constructor scope')
    require(startup['entry_va'] == index['link']['entry'] and
            all(startup['frontier'][k] == v for k, v in index['startup'].items()), 'startup receipt')
    require(named['runtime_authority'] is False and named['observed_gameplay'] is False and
            named['linked_index'] == INDEX, 'frontier scope')
    expected = {'0x6e76d6': 84, '0x6e98c1': 4, '0x6f1b10': 317, '0x7090e5': 1}
    contacts = Counter()
    labels = 0
    for graph in named['roots'].values():
        labels += len(graph['first_stops'])
        for stop in graph['first_stops']:
            if stop['va'] in expected:
                require(stop['kind'] == 'stop' and stop['cause'] == 'emitted-stop' and
                        stop['reason'] == 'indirect-or-local-branch' and stop['destination'] is None and
                        not stop['target'], 'not a cut')
                contacts[stop['va']] += 1
    require(contacts == expected and labels == 7357 and len(named['roots']) == 997, 'named receipt counts')
    return dict(constructor_dispatch=ctor['dispatch_gate'], authorized=ctor['authorized'],
                startup_stops=len(index['startup']['first_stops']), named_roots=len(named['roots']),
                frontier_records=labels, cut_references=contacts)


def verify(args):
    root = args.root.resolve(strict=True)
    require(args.baseline_sha == PRIOR and args.snapshot_sha == INDEX, 'missing or wrong independent pins')
    require((args.post is None) == (args.post_sha is None), 'supply --post and --post-sha together')
    require(args.post is None or args.post_sha == FINAL, 'not the externally reviewed W50 catalog pin')
    snapshot = local(root, args.snapshot, directory=True)
    baseline = local(root, args.baseline, directory=True)
    source, compiler, report, index, generated = snapshot_inputs(root, snapshot)
    prior, sizes, payload, held = prior_project(root, baseline, source, index, generated)
    report.update(mode='pre', catalog=PRIOR, manifest=MANIFEST, source_inputs=len(source),
                  source_bytes=sum(sizes[k] for k in source), manifest_bytes=sizes[SRC],
                  prior_files=len(sizes), prior_bytes=sum(sizes.values()), review_payloads=len(payload), held=held,
                  required_delta=dict(unchanged=515, replaced=[CAT, 'review/query.py'], added=['review/remaps.tsv']),
                  required_remaps=REMAPS, scope='Physical file identity and prior static receipts; no build or launch.')
    report['boundary'] = boundary(baseline, index, payload)
    # Reconstruct the expected W50 catalog from W49 + independent tool and table bytes,
    # even in preflight. No candidate file participates in this prediction.
    reader = local(root, READER)
    query = digest(reader)
    review = overlay(payload, query)
    expected = project_pins(source, review, FINAL)
    changes = delta(prior, expected)
    require(changes == report['required_delta'], 'incorrect delta')
    changed_sizes = {CAT: len(catalog_bytes(review)), 'review/query.py': reader.stat().st_size,
                     'review/remaps.tsv': 5961}
    prospective = sizes | changed_sizes
    require(len(prospective) == len(expected) == 518, 'projection counts')
    report['projected'] = dict(files=len(expected), bytes=sum(prospective.values()), payloads=len(review),
                               sizes=changed_sizes, hashes={k: expected[k] for k in changed_sizes})
    if args.post is not None:
        post = local(root, args.post, directory=True)
        new_sizes = exact_tree(post, expected)
        require(new_sizes == prospective, 'post sizes')
        report.update(mode='post', post_catalog=args.post_sha, post_query=query, post_files=len(new_sizes),
                      post_review_payloads=len(review), post_bytes=sum(new_sizes.values()), delta=changes)
    if args.receipt:
        with Path(__file__).with_name('inventory.tsv').open('x', encoding='ascii', newline='\n') as out:
            out.write('domain\tpath\tbytes\tsha256\tdelta\n')
            for k, v in sorted(compiler.items()):
                out.write(f'compiler\t{k}\t{(root/k).stat().st_size}\t{v}\tunchanged\n')
            for k, v in sorted(prior.items()):
                role = 'replace' if k in (CAT, 'review/query.py') else 'unchanged'
                out.write(f'W49\t{k}\t{sizes[k]}\t{v}\t{role}\n')
            out.write(f'W50\treview/remaps.tsv\t5961\t{REMAPS}\tadd\n')
    return report


def controls():
    refused = []

    def reject(label, fn, *args):
        try:
            fn(*args)
        except ValueError:
            refused.append(label)
            return
        raise AssertionError(label)

    a, b = (sha256(data).hexdigest() for data in (b'old', b'new'))
    old = {'query.py': a, 'helpers/review.cpp': b, 'frontiers.json': a}
    new = overlay(old, b)
    pins = {'generated/test.cpp': a}
    old_project = project_pins(pins, old, sha256(catalog_bytes(old)).hexdigest())
    post = project_pins(pins, new, sha256(catalog_bytes(new)).hexdigest())
    require(delta(old_project, post)['unchanged'] == 4, 'synthetic control count')
    reject('reader unchanged', overlay, old, a)
    reject('held relisted', delta, old_project, post | {'review/helpers/review.cpp': a})
    reject('root manifest replaced', delta, old_project, post | {SRC: a})
    reject('unlisted source', delta, old_project, post | {'hidden.cpp': b})
    reject('review grant', project_pins, pins, new,
           sha256(catalog_bytes(new).replace(b'"runtime_authority": false', b'"runtime_authority": true')).hexdigest())
    reject('coordinated table replacement', project_pins, pins, new,
           sha256(catalog_bytes(new | {'remaps.tsv': a})).hexdigest())
    reject('changed frontier', delta, old_project, post | {'review/frontiers.json': b})
    reject('source drift', delta, old_project, post | {'generated/test.cpp': b})
    reject('missing manifest', delta, old_project, {k: v for k, v in post.items() if k != SRC})
    with TemporaryDirectory(dir=Path(__file__).parent) as tmp:
        root = Path(tmp)
        directory = root / 'generated'
        directory.mkdir()
        unit = directory / 'test.cpp'
        unit.write_bytes(b'old')
        require(exact_tree(root, pins) == {'generated/test.cpp': 3}, 'synthetic physical control')
        unit.write_bytes(b'new')
        reject('same-size replacement', exact_tree, root, pins)
        unit.write_bytes(b'old')
        reject('wrong-case alias', exact_tree, root, {'generated/Test.cpp': a})
        extra = root / 'surplus'
        extra.mkdir()
        reject('unlisted empty directory', exact_tree, root, pins)
        extra.rmdir()
        unit.unlink()
        unit.mkdir()
        reject('directory in place of file', exact_tree, root, pins)
    return dict(positive_controls=2, rejected=refused)


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--root', type=Path, default=Path('.'))
    for parameter in ('baseline', 'snapshot', 'post'):
        cli.add_argument('--' + parameter, type=Path)
        cli.add_argument('--' + parameter + '-sha')
    cli.add_argument('--controls', action='store_true')
    cli.add_argument('--receipt', action='store_true')
    args = cli.parse_args()
    try:
        print(json.dumps(controls() if args.controls else verify(args), indent=2))
    except (OSError, ValueError, KeyError, TypeError) as error:
        cli.error(str(error))
