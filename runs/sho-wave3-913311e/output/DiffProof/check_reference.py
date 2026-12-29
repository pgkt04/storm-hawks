"""Cross-check the auditor's reference (W0 ranges + indexed listing) against W2's recorded whole_rows/ops."""
import csv
import importlib.util
import json
import sys
import time
from pathlib import Path

spec = importlib.util.spec_from_file_location('audit_markers', Path(__file__).with_name('audit_markers.py'))
audit = importlib.util.module_from_spec(spec)
spec.loader.exec_module(audit)
runs = Path(sys.argv[1])
bands = [int(v, 16) for v in sys.argv[2:]]
began = time.perf_counter()
owned = audit.Ownership(runs / 'sho-wave0-913311e/output/client-functions.tsv')
reference = audit.Reference(runs / 'sho-wave2-913311e/export/indexed')
total = dict(bands=len(bands), regions=0, instructions=0, ops=0, holes=0, disagree=0)
with (runs / 'sho-wave2-913311e/derived/inventory/regions.tsv').open(encoding='ascii') as src:
    for row in csv.DictReader(src, delimiter='\t'):
        entry = int(row['entry_va'], 16)
        parts = owned.fragments[entry]
        if any(b not in bands for a, z in parts for b in range(a // audit.BAND * audit.BAND, z, audit.BAND)):
            continue
        body, hole = reference.body(parts)
        total['regions'] += 1
        total['instructions'] += len(body)
        total['ops'] += sum(body.values())
        total['holes'] += hole is not None
        total['disagree'] += (len(body), sum(body.values())) != (int(row['whole_rows']), int(row['ops']))
total['seconds'] = round(time.perf_counter() - began, 2)
print(json.dumps(total))
