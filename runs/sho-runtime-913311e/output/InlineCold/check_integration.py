"""Lower the argv function with the patched generator and apply the repository's row audit. No compile or run.

usage: python -I -B check_integration.py REPO PATCHED_TREE SCRATCH
"""
import csv
import importlib.util
import json
import sys
from pathlib import Path

repo, tree, scratch = (Path(p).resolve() for p in sys.argv[1:])
sys.path[:0] = [str(repo / 'tools/offline'), str(repo / 'tools'), str(tree / 'tools/lift/whole'), str(repo / 'tools/lift')]
import audit_whole
spec = importlib.util.spec_from_file_location('patched_generate', tree / 'tools/lift/whole/generate.py')
generate = importlib.util.module_from_spec(spec)
spec.loader.exec_module(generate)

OWNER = 0x401080
export = repo / 'runs/sho-bringup-913311e/export'
image = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
with (export / 'functions.tsv').open(encoding='utf-8', newline='') as table:
    layout = generate.Layout(csv.DictReader(table, delimiter='\t'))
stops = generate.security_stops(repo / 'tools/offline/checkpoints.tsv')
imports = generate.import_names(image)
compiler = generate.Compiler(layout, image, stops, imports, services=generate.abi.table(imports))
rows = []
for pc, line in generate.integer.listing(export / 'indexed', {OWNER & -generate.integer.BAND}):
    if layout.owner(pc) == OWNER:
        compiler.add(pc, line)
        rows.append(json.loads(line))
sites = compiler.sites.getvalue()
(scratch / '00400000.cpp').write_bytes(compiler.end_band())
source = audit_whole.source_rows(scratch)
import io
stream = io.StringIO(sites)
audit_whole.header(stream, audit_whole.SITES)
compared = 0
for va, size, form, ops in rows:
    kind, target, reason = audit_whole.check_site(stream, hex(va), size, form, ops, hex(OWNER))
    audit_whole.check_source(source, va, hex(va), size, ops, hex(OWNER), kind, target, form, reason)
    compared += form == 'CMPSB.REPE' and kind == 'branch'
assert compared == 3
print(json.dumps({'owner': hex(OWNER), 'rows_audited': len(rows), 'string_compares': compared,
                  'remaining_stops': compiler.stops}))
