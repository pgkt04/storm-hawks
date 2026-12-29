"""Export a private, compiler-only source tree from a reviewed whole-client snapshot.

No binary, Python module, Ghidra database, game installation or working copy is copied.
The supplied index digest must come from the reviewer, not the input directory.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
from stat import S_ISREG
import sys
import tempfile


IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
HASH = re.compile(r'[0-9a-f]{64}')
SOURCE = re.compile(r'(?:tools|tests)/lift/(?:[a-zA-Z0-9_]+/)*[a-zA-Z0-9_]+\.(?:cpp|hpp|inc)')
CMAKE = 'tools/lift/CMakeLists.txt'
GENERATED = {'sources.cmake', 'image_data.cpp', 'program.cpp', 'guest_command.hpp',
             'vfs_bootstrap_catalog.hpp', 'observed_header_fields.hpp'}
GENERATED.update(f'bands/{band:04x}0000.cpp' for band in range(0x40, 0x8b))
GENERATED.update(f'operations/{i:x}.cpp' for i in range(16))


def need(valid, message):
    if not valid:
        raise ValueError(message)


def local_file(root, name):
    path = root / name
    need(S_ISREG(path.lstat().st_mode) and path.resolve(strict=True) == path,
         'linked or non-regular snapshot input')
    return path


def read_record(path, pin):
    need(isinstance(pin, str) and HASH.fullmatch(pin), 'expected a reviewed SHA-256')
    raw = path.read_bytes()
    need(hashlib.sha256(raw).hexdigest() == pin, 'snapshot metadata differs from the reviewed digest')
    return json.loads(raw)


def inventory(index, catalog):
    need(index['input_sha256'] == catalog['inputs']['client'] == IMAGE and index['live_clearance'] is False,
         'not a sealed offline snapshot')
    program = index['program']
    need(index['source_audit']['ok'] and index['source_audit']['kinds'] == program['kinds'] and
         program['functions'] == index['link']['functions'] and program['listing'] == catalog['inputs']['listing'],
         'mismatched source review')
    files = catalog['files']
    need({n for n in files if n.lower().endswith(('.cpp', '.hpp', '.cmake'))} == GENERATED,
         'unexpected generated source set')
    sources = index['source_snapshot']
    need(CMAKE in sources and 'tools/lift/whole/main.cpp' in sources, 'missing native build inputs')
    selected = {}
    cmake_folded = CMAKE.lower()
    for name, pin in sources.items():
        folded = name.lower()
        if folded != cmake_folded and not folded.endswith(('.cpp', '.hpp', '.inc')):
            continue
        need((name == CMAKE or SOURCE.fullmatch(name)) and folded not in selected, 'ambiguous source path')
        selected[folded] = name, pin
    # Validate all case-insensitive aliases before looking up the first one.
    for name in sorted(GENERATED):
        yield 'generated/' + name, 'generated/' + name, files[name]
    for name, pin in selected.values():
        yield 'source/' + name, name, pin


def publish(snapshot, destination, pin):
    snapshot = snapshot.resolve(strict=True)
    # Check the requested directory entry, not the target of a dangling link.
    destination = destination.parent.resolve(strict=True) / destination.name
    need(not os.path.lexists(destination) and not destination.is_relative_to(snapshot),
         'use a fresh, separate output directory')
    index = read_record(local_file(snapshot, 'INDEX.json'), pin)
    catalog_name = 'generated/generated.json'
    catalog = read_record(local_file(snapshot, catalog_name), index['integrity'][catalog_name])
    # Publication happens only after every byte has been checked against the
    # external index. Unlisted files in the snapshot cannot enter this tree.
    with tempfile.TemporaryDirectory(dir=destination.parent) as temporary:
        staging = Path(temporary) / 'tree'
        total = 0
        files = {}
        for name, rel, expected in inventory(index, catalog):
            path = local_file(snapshot, name)
            target = staging / rel
            target.parent.mkdir(parents=True, exist_ok=True)
            digest = hashlib.sha256()
            with path.open('rb') as src, target.open('xb') as out:
                while chunk := src.read(1 << 18):
                    digest.update(chunk)
                    total += out.write(chunk)
            need(digest.hexdigest() == expected, f'changed build input: {rel}')
            files[rel] = expected
        receipt = {'snapshot_index_sha256': pin, 'space': catalog['space'], 'files': files,
                   'live_clearance': False, 'scope': 'Private compile inputs only; no client launch or redistribution.'}
        (staging / 'source-manifest.json').write_text(json.dumps(receipt, indent=2) + '\n', encoding='ascii')
        staging.rename(destination)
    return {'files': len(files), 'bytes': total, 'profile': catalog['space'], 'live_clearance': False}


if __name__ == '__main__':
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('snapshot', type=Path)
    cli.add_argument('destination', type=Path)
    cli.add_argument('--index-sha256', required=True)
    args = cli.parse_args()
    try:
        print(json.dumps(publish(args.snapshot, args.destination, args.index_sha256)))
    except (OSError, ValueError, KeyError, TypeError) as error:
        sys.exit(f'source export refused: {error}')
