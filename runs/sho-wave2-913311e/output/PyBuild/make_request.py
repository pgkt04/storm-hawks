"""Turn the pinned SourceSelect export into a py25_compile request. Sources are hashed, not parsed.

python -I -B make_request.py --export EXPORT_DIR --modules PythonO_modules.json --output request.json
    [--replace entities/client/Bitcasters/CharacterModel=PATH]
"""
import argparse, hashlib, json, os
from pathlib import Path

ap = argparse.ArgumentParser()
ap.add_argument('--export', type=Path, required=True)
ap.add_argument('--modules', type=Path, required=True)
ap.add_argument('--output', type=Path, required=True)
ap.add_argument('--replace', action='append', default=[], metavar='MODULE=PATH')
a = ap.parse_args()
replace = dict(r.split('=', 1) for r in a.replace)
compiled = {m['module']: m for m in json.loads(a.modules.read_bytes())['modules']}
root = json.loads((a.export / 'manifest.json').read_bytes())
rows, skipped = [], []
for m in root['modules']:
    name = m['pyc']['path'].removeprefix(root['root'] + '/').removesuffix('.pyc')
    target = compiled.pop(name)
    if target['sha256'] != m['pyc']['sha256'] or len(target['co_filename']) != 1:
        raise SystemExit(f'{name}: inventories disagree')
    path = replace.pop(name, None)
    if path is None and not m['export'].startswith('candidates/'):
        skipped.append(name)
        continue
    path = Path(path) if path else a.export / m['export']
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    if path == a.export / m['export'] and digest != m['source']['sha256']:
        raise SystemExit(f'{name}: exported source changed')
    rows.append({'module': name, 'source': Path(os.path.abspath(path)).as_posix(), 'sha256': digest,
                 'co_filename': target['co_filename'][0], 'mtime': target['header_mtime']})
if compiled or replace:
    raise SystemExit(f'unmatched modules: {sorted(compiled) + sorted(replace)}')
raw = (json.dumps({'schema': 1, 'modules': rows}, indent=1) + '\n').encode()
with open(a.output, 'xb') as f:
    f.write(raw)
print(json.dumps({'modules': len(rows), 'skipped': skipped, 'request_sha256': hashlib.sha256(raw).hexdigest()}))
