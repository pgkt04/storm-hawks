"""Publish a private, offline C++ source project with separate read-only review data."""
import argparse
from collections import Counter
from hashlib import sha256
import io
import json
import os
from pathlib import Path
import re
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import bindings
import sitefast
import source_tree
import startup
import review_scopes
import review_remaps
from source_tree import local_file, need


SNAPSHOT = bindings.RUNS/'sho-machine-fields-913311e'
INDEX = '219b71f683477d79fdd43855454ad93cfbcf51dccaffc56c9745d8e2c2664c1b'
MANIFEST = 'ffe6b1b37a86064cd09a48f2a82e5b552b313a392e6a6b7a8b9f2adcb9d7ecdc'
CONSTRUCTORS = '1bc9c2fb905f3882a0844921eae3138371b02c566f200457705d0052a85e295e'
VIEWS = {
    'methods': ('detached-methods', '011be44195516df659936d14cf998c8802f325ac6aedc153c9b761be17793c8c'),
    'helpers': ('motion-helpers', '961cedf3b3bacfcf9f1927f2c8c67929d13d66a83665eb8789f535c17d380d8e'),
    'mixed': ('mixed-tails', 'a75b758b0d3fcb320c19dfac468cd48a710b9923c50fc4694797b427d38b5ae1'),
}
DEFINITION = re.compile(rb'^(?:bool|void) (op_\w+_[0-9a-f]{16})\(Client& m,u32 pc(?:,Word p\d+)*\) \{\n(?:    [^\n]*\n)+\}\n', re.M)


def definitions(path, source):
    previous, line = 0, 1
    for match in DEFINITION.finditer(source):
        line += source.count(b'\n', previous, match.start())
        end = line + source.count(b'\n', match.start(), match.end()) - 1
        yield match[1].decode('ascii'), path, line, end
        previous, line = match.end(), end+1


def kernel_rows(domain, sources, count):
    definitions_by_name = sorted(item for name, raw in sources for item in definitions(name, raw))
    need(len(definitions_by_name) == len({d[0] for d in definitions_by_name}) == count,
         'missing or duplicate operation definitions: '+domain)
    return ''.join(f'{domain}\t{symbol}\t{path}\t{line}\t{end}\n' for symbol, path, line, end in definitions_by_name)


def bands(root, payload, put, targets, expected):
    """Recheck each row with the real statement grammar before indexing its case line."""
    counts = Counter()
    switches = sitefast.switch_table.parse(payload('switches.tsv'))
    source = io.BytesIO(payload('sites.tsv'))
    need(source.readline() == sitefast.HEADER+b'\n', 'site header changed')
    end = 0
    for band in range(0x400000, 0x8b0000, 65536):
        code = (root/f'generated/bands/{band:08x}.cpp').read_bytes()
        out = io.BytesIO()
        out.write(sitefast.HEADER+b'\tline\n')
        prev, line = 0, 1
        for token in sitefast.records(code):
            raw = source.readline()
            fields, pc, end = sitefast.join(raw, token, band, end, switches)
            line += code.count(b'\n', prev, token.start())
            prev = token.start()
            out.write(raw[:-1]+b'\t'+str(line).encode()+b'\n')
            counts[fields[5]] += 1
            if pc in targets:
                need(targets[pc].get('line') == line, 'active binding moved')
        put(f'bands/{band:08x}.tsv', out.getvalue())
    need(not source.read(1) and {k.decode(): v for k, v in counts.items()} == expected, 'incomplete case ledger')


def frontiers(payload, checkpoints, targets):
    """Only confirmed named code entries may be separate structural review roots."""
    switches = sitefast.switch_table.parse(payload('switches.tsv'))
    policy = {int(r['primary_va'], 16): r for r in checkpoints if r['image'] == 'sho'}
    with io.BytesIO(payload('sites.tsv')) as stream:
        lookup = startup.index_sites(stream, switches)
        roots = {hex(pc): startup.walk(lookup, policy, 2000, 32, root=pc, paths=True)
                 for pc, item in targets.items() if item['status'] == 'entry'}
    need(len(roots) == 997, 'changed set of named roots')
    report = dict(schema=1, scope='named-static-frontiers', linked_index=INDEX, runtime_authority=False,
                  observed_gameplay=False, roots=roots)
    return (json.dumps(report, sort_keys=True, separators=(',', ':'))+'\n').encode('ascii')


def review(root):
    folder = root/'review'
    folder.mkdir()
    files = {}

    def put(name, raw):
        path = folder/name
        path.parent.mkdir(exist_ok=True)
        with path.open('xb') as stream:
            stream.write(raw)
        files[name] = sha256(raw).hexdigest()

    signed = source_tree.read_record(local_file(SNAPSHOT, 'INDEX.json'), INDEX)
    payload = bindings.snapshot(SNAPSHOT, INDEX)
    bindings.checked(root/'source-manifest.json', MANIFEST)
    for name in ('functions.tsv', 'gaps.tsv', 'services.tsv', 'switches.tsv'):
        put(name, payload(name))
    for name in ('startup.json', 'cold.json', 'constructors.json', 'constructors.tsv'):
        rel = 'checks/'+name
        pin = CONSTRUCTORS if name == 'constructors.tsv' else signed['integrity'][rel]
        put(name, bindings.checked(local_file(SNAPSHOT, rel), pin))
    for name, path, pin in [('labels.tsv', bindings.LABELS/'labels.tsv', bindings.LABEL_SHA),
                            ('refs.tsv', bindings.LABELS/'refs.tsv', bindings.REF_SHA),
                            ('uses.tsv', bindings.USES, bindings.USE_SHA)]:
        put(name, bindings.checked(path, pin))
    labels, _ = bindings.read_labels()
    targets = bindings.locate(labels, payload)
    bands(root, payload, put, targets, signed['program']['kinds'])
    operations = (f'generated/operations/{i:x}.cpp' for i in range(16))
    kernels = ['domain\tsymbol\tpath\tline\tend\n', kernel_rows('active',
               ((name, (root/name).read_bytes()) for name in operations), signed['program']['instruction_bodies'])]
    for domain, (stem, pin) in VIEWS.items():
        path = bindings.RUNS/f'sho-{stem}-913311e/sources'
        manifest = bindings.checked(local_file(path, 'manifest.json'), pin)
        spec = json.loads(manifest)
        need(spec['runtime_authority'] is False and spec['linked'] is False and
             spec['owners'] == 'bf2fcabcbaf852dea279db0ddd1d25f03f2dd2ebfc1c7792e10b220d65610142',
             'not a detached view of the confirmed owner table')
        put(domain+'/manifest.json', manifest)
        for name, digest in spec['files'].items():
            put(domain+'/'+name, bindings.checked(local_file(path, name), digest))
        file = f'review/{domain}/review.cpp'
        raw = (root/file).read_bytes()
        kernels.append(kernel_rows(domain, [(file, raw)], spec['kernels']))
        lines = raw.splitlines()
        for row in bindings.rows((folder/domain/'locations.tsv').read_bytes()):
            key, line = int(row['pc'], 16), int(row['line'])
            need(0 < line <= len(lines) and lines[line-1] == f'case {key:#x}:'.encode(), 'wrong detached location')
            if key in targets:
                need(domain not in targets[key] and row['entry'] == row['pc'], 'ambiguous named packet')
                targets[key][domain] = line
    put('kernels.tsv', ''.join(kernels).encode('ascii'))
    table = ['target\tstatus\towner\tactive\tmethods\thelpers\tmixed\n']
    for address, item in sorted(targets.items()):
        lines = [str(item.get(key, '')) for key in ('line', *VIEWS)]
        need((item['status'] == 'data') == (not any(lines)), 'missing source or code/data collision')
        table.append('\t'.join([hex(address), item['status'], item['owner'], *lines])+'\n')
    put('targets.tsv', ''.join(table).encode('ascii'))
    # The new observation layer must not silently replace an older table or
    # change which code belongs to the linked project.
    prior = bindings.RUNS/'sho-readable-913311e/project/review/catalog.json'
    inherited = source_tree.read_record(prior, review_scopes.CATALOG)['files']
    del inherited['query.py']
    need(files == inherited, 'existing review contents changed')
    observations, contacts = review_scopes.indices(folder, targets)
    need(sha256(observations).hexdigest() == 'fa03e7453f87930a878b8040dac8b38eaa20a1d20b2d30f4c240621828eb04db',
         'different named observations')
    need(sha256(contacts).hexdigest() == 'bb040cb82e9127c8155f40dfb0ed0f74e64d3c754d5d37dfe6a1a377cebc3579',
         'different literal contact ledger')
    put('orphans.tsv', observations)
    put('contacts.tsv', contacts)
    complete = bindings.RUNS/'sho-unowned-scopes-913311e/project/review/catalog.json'
    previous = source_tree.read_record(complete, 'd8b3076b0a0e2a749b78ed83f044cf99d8df463af1d5ccd2dc1118b35e4c71ed')
    previous['files'].pop('query.py')
    need(files == previous['files'], 'previous reader inputs changed')
    checkpoints = json.loads((folder/'startup.json').read_bytes())['checkpoint_review']
    paths = frontiers(payload, checkpoints, targets)
    put('frontiers.json', paths)
    need(files['frontiers.json'] == '8105b8435b88743375897c4f9fa9c427b789829cef2fab853e4bfd551a3a2d88',
         'changed named cut paths')
    hints = review_remaps.emit(payload, folder, paths)
    need(sha256(hints).hexdigest() == '5571f8b9f208e70e364009ec00a79d897476a0a7990c2c3e0551b7bf548188dc',
         'changed literal branch evidence')
    put('remaps.tsv', hints)
    put('query.py', Path(__file__).with_name('query_source.py').read_bytes())
    catalog = dict(schema=1, scope='static-source-review', linked_index=INDEX, source_manifest=MANIFEST,
                   runtime_authority=False, observed_gameplay=False, files=files)
    data = (json.dumps(catalog, sort_keys=True, indent=2)+'\n').encode('ascii')
    (folder/'catalog.json').write_bytes(data)
    return dict(catalog_sha256=sha256(data).hexdigest(), targets=len(targets), review_files=len(files))


def publish(destination):
    destination = destination.parent.resolve(strict=True) / destination.name
    need(not os.path.lexists(destination) and not destination.is_relative_to(SNAPSHOT), 'use a fresh separate project')
    with TemporaryDirectory(dir=destination.parent) as tmp:
        root = Path(tmp)/'project'
        result = source_tree.publish(SNAPSHOT, root, INDEX)
        result.update(review(root))
        root.rename(destination)
        return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('destination', type=Path)
    try:
        print(json.dumps(publish(cli.parse_args().destination), indent=2))
    except (OSError, ValueError, KeyError) as error:
        cli.error(str(error))
