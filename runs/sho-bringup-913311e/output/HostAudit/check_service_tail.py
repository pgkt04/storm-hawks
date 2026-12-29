"""Do callers read registers a service leaves unspecified? Static data-flow, no evaluation.
Usage: python -I -B check_service_tail.py REPO TOOLS_LIFT_DIR IMPORT_REVIEW_SITES_TSV
Follows both arms from each resume until every byte is overwritten or a CALL/RET/unlisted edge."""
from collections import Counter
import csv
import json
from pathlib import Path
import sys

repo, lift, sites = (Path(a).resolve() for a in sys.argv[1:])
sys.path.insert(0, str(lift / 'integer'))
import emit

VOID = {'system_filetime', 'startup_info'}
VISIT_LIMIT = 2000
rows = [r for r in csv.DictReader(sites.open(encoding='ascii'), delimiter='\t') if r['eligibility'] == 'exact_same_owner']
bands = {int(r['resume'], 16) // emit.BAND * emit.BAND for r in rows}
code = dict(emit.listing(repo / 'runs/sho-wave3-913311e/export/indexed', bands))
reads, ends = [], Counter()
for row in rows:
    start = int(row['resume'], 16)
    stale = frozenset(range(4, 12)) | emit.FLAGS | (frozenset(range(4)) if row['service'] in VOID else frozenset())
    todo, seen = [(start, stale)], set()
    while todo:
        pc, live = todo.pop()
        if not live or (pc, live) in seen:
            ends['overwritten'] += not live
            continue
        seen.add((pc, live))
        if len(seen) > VISIT_LIMIT:
            raise SystemExit(f'visit limit at {row["pc"]}')
        if pc not in code:
            ends['unlisted'] += 1
            continue
        _, size, form, ops = json.loads(code[pc])
        for op, out, ins in ops:
            zeroing = op in ('INT_XOR', 'INT_SUB') and ins[0] == ins[1]
            for space, offset, width in ins:
                # Shifts read an old flag only for a zero count; check_pinned.py proves the mask.
                masked = form in emit.SHIFT_FORMS and offset in emit.FLAGS
                if space == 'register' and not zeroing and not masked and live & set(range(offset, offset + width)):
                    reads.append((row['pc'], row['service'], hex(pc), form, offset))
            if out and out[0] == 'register':
                live -= set(range(out[1], out[1] + out[2]))
        if form in ('CALL', 'RET'):
            ends[form] += 1
            continue
        target = ops[-1][2][0] if ops and ops[-1][0] in ('BRANCH', 'CBRANCH', 'BRANCHIND') else None
        if target:
            if target[0] == 'ram' and ops[-1][0] != 'BRANCHIND':
                todo.append((target[1], live))
            else:
                ends['indirect'] += 1
        if form != 'JMP':
            todo.append((pc + size, live))
print(json.dumps({'sites': len(rows), 'stale_reads': sorted(set(reads)), 'path_ends': ends}, indent=1))
