"""Apply inert bytecode-derived edits; leave the archived candidate and game unchanged."""
import hashlib
import json
from pathlib import Path
import runpy

HERE = Path(__file__).resolve().parent
WAVE = HERE.parent
REPO = WAVE.parents[1]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def apply(source, target, ledger):
    for data, key in ((source, 'source'), (target, 'new')):
        if digest(data) != ledger['inputs'][key]['sha256']:
            raise ValueError('incorrect ' + key + ' identity')
    offset = len(source)
    result = bytearray(source)
    for edit in sorted(ledger['edits'], key=lambda e: e['byte_start'], reverse=True):
        lo, hi = edit['byte_start'], edit['byte_end']
        if not (0 <= lo <= hi <= offset and source[lo:hi] == edit['expected'].encode('ascii')):
            raise ValueError('preimage or range failed')
        if source[:lo].count(b'\n') + 1 != edit['line']:
            raise ValueError('source line mismatch')
        if edit['kind'] == 'insert' and (lo != hi or not source[lo:].lstrip().startswith(edit['source_anchor'].encode('ascii'))):
            raise ValueError('invalid insertion anchor')
        if edit['replacement'].strip() != edit['new']['text'].strip():
            raise ValueError('bytecode rendering mismatch')
        result[lo:hi] = edit['replacement'].encode('ascii')
        offset = lo
    return bytes(result)


def main():
    ledger = json.loads((WAVE / 'output/CharacterDelta/ledger.json').read_bytes())
    source = (WAVE / 'output/SourceSelect/export/unverified/entities/client/Bitcasters/CharacterModel.py.txt').read_bytes()
    target = (REPO / 'Storm Hawks Sky Race/dev/res/entities/client/Bitcasters/CharacterModel.pyc').read_bytes()
    candidate = apply(source, target, ledger)
    checker = REPO / 'runs/sho-wave0-913311e/output/PythonO_inventory.py'
    if digest(checker.read_bytes()) != '2bdd4dba931be70a29e6ec36c68e44225c2d33e0a49bad13f5289f600ac51487':
        raise ValueError('unreviewed analysis script')
    tools = runpy.run_path(str(checker))
    features = tools['pyc_features'](target)
    result = {key: tools['compare'](features, tools['src_features'](data)) for key, data in [('archive', source), ('derived', candidate)]}
    result.update(edits=len(ledger['edits']), source_sha256=digest(source), target_sha256=digest(target),
                  derived_sha256=digest(candidate), bytecode_equivalence='NOT_TESTED')
    if result['archive']['distance'] == 0 or result['derived']['distance'] != 0:
        raise ValueError('structural comparison did not close the recorded difference')
    for name, data in [('CharacterModel.py.txt', candidate), ('comparison.json', (json.dumps(result, indent=2) + '\n').encode())]:
        path = HERE / 'script' / name
        if not path.exists() or path.read_bytes() != data:
            path.write_bytes(data)
    print(json.dumps({k: result[k]['verdict'] for k in ('archive','derived')}))


if __name__ == '__main__':
    main()
