"""Join the two pinned recovery stages into a compiler request. No compiler launch."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import inventory

MANIFEST = '16c6659f42e633e25a98c6e25102bb3b2c44effd12df51e460491008279340d6'
LEDGER = 'a99dd7c8d27195edb22120775cfb7e2f379b553312040a2bae4bba38c2f7225d'


def prepare(root, wave):
    rows = inventory.select(inventory.load(wave / 'output/PyInventory/manifest.json', MANIFEST))
    directory = wave / 'derived/docstrings'
    raw = (directory / 'ledger.json').read_bytes()
    if hashlib.sha256(raw).hexdigest() != LEDGER:
        raise ValueError('unrecognized correction ledger')
    records = [r for r in json.loads(raw)['records'] if r['selected']]
    updates = {r['pyc']: r for r in records}
    if len(records) != len(rows) or len(updates) != len(rows):
        raise ValueError('incomplete or duplicate correction entries')
    modules = []
    for row in rows:
        pyc = row['pyc']
        rec = updates.pop(pyc['path'])
        _, source = inventory.read_pair(root, row)
        path = root / row['candidate']['path']
        if (rec['source'] != row['candidate']['path'] or rec['source_sha256'] != row['candidate']['sha256']
                or rec['pyc_sha256'] != pyc['sha256'] or len(pyc['recorded_co_filename']) != 1):
            raise ValueError(f"candidate lineage mismatch: {row['module']}")
        if rec['patches']:
            path = directory / rec['relative_output']
            if not path.resolve().is_relative_to(directory.resolve()) or path.is_symlink():
                raise ValueError('redirected reconstruction')
            source = path.read_bytes()
        digest = hashlib.sha256(source).hexdigest()
        if digest != rec['output_sha256']:
            raise ValueError(f"changed reconstruction: {row['module']}")
        modules.append({'module': row['module'].removesuffix('.pyc'),
                        'source': Path(os.path.relpath(path, wave)).as_posix(), 'sha256': digest,
                        'co_filename': pyc['recorded_co_filename'][0], 'mtime': pyc['header_mtime']})
    return {'schema': 1, 'modules': modules}


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('wave', type=Path)
    args = parser.parse_args()
    request = prepare(Path(__file__).resolve().parents[2], args.wave.resolve())
    data = (json.dumps(request, indent=1) + '\n').encode()
    dest = args.wave / 'request.json'
    if not dest.exists() or dest.read_bytes() != data:
        dest.write_bytes(data)
    print(json.dumps({'modules': len(request['modules']), 'request_sha256': hashlib.sha256(data).hexdigest(),
                      'compiler_equivalence': 'NOT_TESTED'}))
