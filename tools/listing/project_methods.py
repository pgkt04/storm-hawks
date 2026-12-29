"""Project unchanged Ghidra owner rows through an independent method-extent review."""
import csv
import hashlib
import io
import json
import os
from pathlib import Path
import sys


ROOT = Path(__file__).resolve().parents[2] / 'runs'
TRIAL = ROOT / 'sho-methods-913311e'
PRIOR = ROOT / 'sho-init-913311e/export/functions.tsv'
PINS = {
    PRIOR: 'd60d2f5078df36870fa1a2d9294481a1f49fd261d4bc41744ba7a2001b9c81b3',
    TRIAL / 'export/functions.tsv': '6ad64025814a80a6416749c2a557eb5bca113faadf3cdc3f86beab4ae132e759',
    TRIAL / 'export/repair.json': 'b51c8c92b14e246032cb0aa1d053cf6455b17c35895aa8ff7de74690c472596e',
    TRIAL / 'export/indexed/index.json': 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db',
    TRIAL / 'proposed.tsv': '01e2e89e5fa53140d91c05e735727f63cd324fa6e1d892e65b498779528ab1e1',
    TRIAL / 'checks/evidence-geometry.json': '434925f402dab1f2d5e56561f6dfac4e67657ae4aef99c939c4375e733ab2c11',
}


def require(test, message):
    if not test:
        raise ValueError(message)


def pinned(path):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == PINS[path], f'unreviewed input: {path.name}')
    return data


def select(prior, trial, geometry, cells):
    """Keep every prior row intact. Never split a body or approximate a disputed extent."""
    def entries(table):
        header, *lines = table.splitlines(keepends=True)
        rows = {int(row.partition(b'\t')[0], 16): row for row in lines}
        require(len(rows) == len(lines) and list(rows) == sorted(rows), 'duplicate or unsorted owners')
        return header, rows

    header, old = entries(prior)
    other, new = entries(trial)
    require(header == other and all(new.get(k) == row for k, row in old.items()), 'prior owner changed')
    records = {int(k, 16): v for k, v in geometry['records'].items()}
    require(new.keys() - old.keys() == cells.keys() == records.keys(), 'proposal set differs')
    accepted, held = set(), {}
    for va, item in records.items():
        require(hex(cells[va]) in item['cells'], 'unconfirmed table cell')
        row = new[va].decode('utf-8').rstrip('\r\n').split('\t')
        require(row[2] == '0', 'new import thunk')
        if item['hold']:
            held[hex(va)] = item['hold']
            continue
        part, = item['components']
        start, end = int(part['start'], 16), int(part['end_exclusive'], 16)
        require(va == start < end and row[5] == f'{start:08x}-{end-1:08x}' and
                int(row[4]) == item['bytes'] == end - start, 'disagreed method extent')
        accepted.add(va)
    require(accepted == {int(v, 16) for v in geometry['single_extent_candidates']}, 'inconsistent holds')
    return header + b''.join(row for va, row in new.items() if va in old or va in accepted), held


def project():
    raw = TRIAL / 'export'
    study = pinned(TRIAL / 'checks/evidence-geometry.json')
    proposals = pinned(TRIAL / 'proposed.tsv')
    cells = {int(r['entry'], 16): int(r['cell'], 16)
             for r in csv.DictReader(io.StringIO(proposals.decode('ascii')), delimiter='\t')}
    table, held = select(pinned(PRIOR), pinned(raw / 'functions.tsv'), json.loads(study), cells)
    report = json.loads(pinned(raw / 'repair.json'))
    index = json.loads(pinned(raw / 'indexed/index.json'))
    for name, sha in index['artifacts'].items():
        with (raw / 'indexed' / name).open('rb') as stream:
            require(hashlib.file_digest(stream, 'sha256').hexdigest() == sha, 'indexed listing changed')
    report['method_review'] = {'trial_map': report['functions_sha256'], 'held': held,
                               'geometry': hashlib.sha256(study).hexdigest(), 'dispatch_authorized': False}
    report['internal_entries'] -= len(held)
    report['functions_sha256'] = hashlib.sha256(table).hexdigest()
    report['additional_entries']['method_defined'] -= len(held)
    report['additional_entries']['method_held'] = len(held)
    base = TRIAL / 'approved'
    base.mkdir(exist_ok=False)
    out = base / 'export'
    (out / 'indexed').mkdir(parents=True)
    # The projection adds no listing bytes. Share only sealed immutable inputs.
    for name in ['index.json', *index['artifacts']]:
        os.link(raw / 'indexed' / name, out / 'indexed' / name)
    for rel in ('proposed.tsv', 'export/method_outcomes.tsv', 'output/TlsShape/operands.tsv',
                'output/DataImport/receipt.json', 'output/ImportStubs/sites.tsv'):
        (base / rel).parent.mkdir(parents=True, exist_ok=True)
        os.link(TRIAL / rel, base / rel)
    (base / 'checks').mkdir()
    (out / 'functions.tsv').write_bytes(table)
    (out / 'repair.json').write_text(json.dumps(report, indent=2) + '\n', encoding='ascii', newline='\n')
    return report['method_review'] | {'entries': report['internal_entries'], 'functions': report['functions_sha256']}


if __name__ == '__main__':
    try:
        print(json.dumps(project(), indent=2))
    except (OSError, ValueError) as error:
        sys.exit(str(error))
