"""Collect the selected private Python 2.5 candidates as inert text, never compiled or imported."""
import argparse
from collections import Counter
from hashlib import sha256
import json
import os
from pathlib import Path
import sys
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parent))
import compare_catalog as catalog


ROOT = Path(__file__).resolve().parents[2]
DESTINATION = 'catalog.json'
SOURCES = ('runs/sho-wave1-913311e/output/SourceSelect/export/candidates/',
           'runs/sho-wave1-913311e/derived/script/',
           'runs/sho-wave2-913311e/derived/docstrings/reconstructed/candidates/')


def material(root, selected):
    """Only the three known candidate roots; never read a pyc or a compiler report path."""
    records = {}
    for name, item in sorted(selected.items()):
        catalog.components(name)
        catalog.need(name == item.module and item.source.startswith(SOURCES) and item.source.endswith('.py.txt'),
                     'outside the approved inert source roots: '+name)
        data = catalog.read_file(root, item.source, catalog.MAX_SOURCE)
        pin = sha256(data).hexdigest()
        catalog.need(pin == item.request['sha256'], 'selected text changed: '+name)
        key = name+'.py.txt'
        records[key] = dict(sha256=pin, size=len(data), lineage=item.lineage,
                            selected_input=item.source, original_pyc_sha256=item.target_sha)
        yield key, data
    record = dict(schema=1, scope='unverified Python 2.5 source candidates only',
                  compiler_status='NOT_TESTED', runtime_authority=False,
                  selection_sha256=catalog.REQUEST, files=records)
    yield DESTINATION, (json.dumps(record, sort_keys=True, indent=2)+'\n').encode('ascii')


def verify(directory, expected):
    catalog.inspect(directory, True)
    names = set()
    for item in directory.rglob('*'):
        catalog.inspect(item, item.is_dir())
        if not item.is_dir():
            names.add(item.relative_to(directory).as_posix())
    result = {}
    for name, data in expected:
        catalog.need(name in names, 'missing selected file: '+name)
        names.remove(name)
        raw = catalog.read_file(directory, name, catalog.MAX_SOURCE)
        catalog.need(data == raw, 'different candidate output: '+name)
        if name == DESTINATION:
            result = json.loads(data)
            index = sha256(data).hexdigest()
    catalog.need(not names, 'additional unreviewed files in the candidate tree')
    records = result['files']
    return dict(index_sha256=index, files=len(records), bytes=sum(r['size'] for r in records.values()),
                lineage=Counter(r['lineage'] for r in records.values()), compiler_status=result['compiler_status'],
                runtime_authority=False)


def publish(root, destination, selected):
    destination = destination.parent.resolve(strict=True)/destination.name
    catalog.need(not os.path.lexists(destination), 'use a fresh output directory')
    with TemporaryDirectory(dir=destination.parent) as temporary:
        stage = Path(temporary)/'candidates'
        for name, data in material(root, selected):
            path = stage/name
            path.parent.mkdir(parents=True, exist_ok=True)
            with path.open('xb') as stream:
                stream.write(data)
        result = verify(stage, material(root, selected))
        stage.rename(destination)
        return result


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('directory', type=Path)
    cli.add_argument('--verify', action='store_true', help='compare an existing tree against the pinned selection')
    options = cli.parse_args()
    try:
        items = catalog.load_catalog(ROOT)
        report = (verify(options.directory, material(ROOT, items)) if options.verify else
                  publish(ROOT, options.directory, items))
        print(json.dumps(report, sort_keys=True, indent=2))
    except (catalog.EvidenceError, OSError, ValueError, KeyError) as error:
        cli.error(str(error))
