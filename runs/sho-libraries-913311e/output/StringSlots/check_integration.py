"""Build generate.patch from the current generator and preview 401080 with it, in memory only.

python -I -B check_integration.py REPO LOGDIR. Writes the patch beside this file and C++ text under LOGDIR.
"""
import csv
import difflib
import hashlib
import io
import json
import sys
from pathlib import Path

here = Path(__file__).resolve().parent
repo, logs = Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()
target = repo / 'tools/lift/whole/generate.py'
source = target.read_text('utf-8')
sha = hashlib.sha256((here / 'grants.tsv').read_bytes()).hexdigest()

EDITS = [
    ('import frame_rules\n', 'import frame_rules\nimport import_flow\n'),
    ("HEADER_PCS = frozenset(", f"STRING_SLOTS_SHA = '{sha}'\nHEADER_PCS = frozenset("),
    ('stubs=None, command=None):\n', 'stubs=None, command=None, slots=None):\n'),
    ('        self.command = command\n', '        self.command = command\n        self.slots = slots or {}\n        self.slots_used = set()\n'),
    ("            require(va not in self.denied, self.denied.get(va, 'offline-policy'))\n",
     "            require(va not in self.denied, self.denied.get(va, 'offline-policy'))\n"
     "            if va in self.slots:\n"
     "                grant = self.slots[va]\n"
     "                line = import_flow.lower(row, self.image[va - integer.BASE:resume - integer.BASE], grant, integer.RAM)\n"
     "                self.slots_used.add(va)\n"
     "                if grant['role'] == 'bind':\n"
     "                    return 'native', line, ''\n"
     "                self.effects.append((va, self.services[grant['slot']], grant['import']))\n"
     "                return 'service', line, ''\n"),
    ('#include "service.hpp"\\nnamespace whole {', '#include "service.hpp"\\n#include "text_calls.hpp"\\nnamespace whole {'),
    ("thread_view, return_frame,\n               boot,", "thread_view, return_frame, import_flow,\n               boot,"),
    ("export.parent / 'output/DataImport/receipt.json', export / 'indexed/sho.text.jsonl.gz.widths',",
     "export.parent / 'output/DataImport/receipt.json', export.parent / 'output/StringSlots/grants.tsv',\n"
     "             export / 'indexed/sho.text.jsonl.gz.widths',"),
    ("    compiler = Compiler(layout, image, denied, imports, services=abi.table(imports), frames=rules, stubs=stubs, command=command)\n",
     "    services = abi.table(imports)\n"
     "    slots = import_flow.plan((export.parent / 'output/StringSlots/grants.tsv').read_bytes(), STRING_SLOTS_SHA,\n"
     "                             image, layout, imports, services)\n"
     "    compiler = Compiler(layout, image, denied, imports, services=services, frames=rules, stubs=stubs,\n"
     "                        command=command, slots=slots)\n"),
    ("    require(stubs.keys() <= {pc", "    require(compiler.slots_used == slots.keys(), 'incomplete string slot coverage')\n    require(stubs.keys() <= {pc"),
]
changed = source
for old, new in EDITS:
    if changed.count(old) != 1:
        raise SystemExit(f'anchor {changed.count(old)}x: {old!r}')
    changed = changed.replace(old, new)
name = 'tools/lift/whole/generate.py'
patch = ''.join(difflib.unified_diff(source.splitlines(True), changed.splitlines(True), 'a/' + name, 'b/' + name))
(here / 'generate.patch').write_text(patch, 'utf-8', newline='\n')

# Preview: the reviewed table is read from this directory instead of its installed location.
sys.path.insert(0, str(here))
preview = changed.replace("export.parent / 'output/StringSlots/grants.tsv'", f"Path({str(here / 'grants.tsv')!r})")
space = {'__name__': 'preview', '__file__': str(target)}
exec(compile(preview, str(target), 'exec'), space)
binary = (repo / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
denied = space['security_stops'](repo / 'tools/offline/checkpoints.tsv')
table = list(csv.DictReader(io.StringIO((here / 'grants.tsv').read_text('ascii')), delimiter='\t'))
if {int(r['pc'], 16) for r in table} & denied.keys():
    raise SystemExit('a grant overlaps an offline checkpoint')
for owner in sorted({int(r['owner'], 16) for r in table}):
    result, _ = space['emit'](logs / 'preview', space['EXPORT'], binary, denied, owner)
    text = (logs / f'preview/{owner:08x}.cpp').read_text('ascii')
    lines = [l for l in text.splitlines() if l.startswith('text_calls::')]
    want = sum(int(r['owner'], 16) == owner for r in table)
    if len(lines) != want:
        raise SystemExit('missing generated site')
    print(json.dumps({k: v for k, v in result.items() if k != 'reasons'}), *lines, sep='\n')
print('patch', hashlib.sha256((here / 'generate.patch').read_bytes()).hexdigest(), 'grants', sha)
