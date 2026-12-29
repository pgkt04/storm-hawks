"""Read original listing shapes for named, unowned cases. No disassembly or owner edits.

Run collect and publish in separate managed requests. This is a candidate range
observation, never a change to the owner map or an assertion of reachability.
"""
import csv
from hashlib import sha256
import io
import json
from pathlib import Path
from tempfile import TemporaryDirectory

from listing.gap_scan import packet
from listing.owner_overlay import IMAGE, RUNS, original, pinned, require


ROOT = RUNS/'sho-unowned-scopes-913311e'
CATALOG = '60fe03ebdf93f956979a68cdc789cae4f188cc0eccaaa1f0c198f61f2e90b290'
TARGETS = 'c2f91bae144c7dadcb1be139e04ba29f6adb925862e2a506d110d724785af70a'


def targets():
    folder = RUNS/'sho-readable-913311e/project/review'
    proof = json.loads(pinned(folder/'catalog.json', CATALOG))
    require(proof['files']['targets.tsv'] == TARGETS and proof['runtime_authority'] is False,
            'different named source map')
    data = pinned(folder/'targets.tsv', TARGETS)
    rows = csv.DictReader(io.StringIO(data.decode('ascii')), delimiter='\t')
    return [int(r['target'], 16) for r in rows if r['status'] == 'unowned']


def collect(program):
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.util.task import TaskMonitor

    original(program)
    image = pinned(RUNS.parent/'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    listing = program.getListing()
    functions = program.getFunctionManager()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    records, shapes, holds = {}, {}, {}
    for start in targets():
        key, pc = hex(start), addr(start)
        if listing.getInstructionAt(pc) is None or functions.getFunctionContaining(pc) is not None:
            holds[key] = 'not a vacant instruction start'
            continue
        body = CreateFunctionCmd.getFunctionBody(program, pc, False, TaskMonitor.DUMMY)
        if not body.contains(pc) or functions.getFunctionsOverlapping(body).hasNext():
            holds[key] = 'ambiguous entry or existing function'
            continue
        spans = [[int(r.getMinAddress().getOffset()), int(r.getMaxAddress().getOffset())+1]
                 for r in body.getAddressRanges()]
        if not all(0x401000 <= lo < hi <= 0x8a37f7 for lo, hi in spans):
            holds[key] = 'outside original text'
            continue
        pending = []
        for item in listing.getInstructions(body, True):
            row, tape, code = packet(program, item)
            va, length = row[:2]
            require(image[va-0x400000:va-0x400000+length].hex() == code, 'different source bytes')
            pending.append((va, [row, tape, code]))
        if sum(rec[0][1] for va, rec in pending) != int(body.getNumAddresses()):
            holds[key] = 'not tiled by original instructions'
            continue
        for va, rec in pending:
            require(records.setdefault(va, rec) == rec, 'conflicting instruction witness')
        shapes[key] = spans
    original(program)
    return records, shapes, holds


def publish(program, result):
    original(program)
    records, shapes, holds = result
    require(set(shapes).isdisjoint(holds) and set(shapes) | set(holds) == set(map(hex, targets())),
            'incomplete target census')
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    funcs = program.getFunctionManager()
    require(all(funcs.getFunctionContaining(addr(int(start, 16))) is None for start in shapes),
            'an observed entry acquired an owner')
    with TemporaryDirectory(dir=ROOT) as tmp:
        folder = Path(tmp)/'trial'
        folder.mkdir()
        digest = sha256()
        with (folder/'packets.jsonl').open('xb') as stream:
            for pc in sorted(records):
                line = (json.dumps(records[pc], separators=(',', ':'))+'\n').encode('ascii')
                digest.update(line)
                stream.write(line)
        meta = dict(schema=1, image=IMAGE, targets=TARGETS, catalog=CATALOG, rows=len(records),
                    packets=digest.hexdigest(), ranges=shapes, held=holds, read_only=True, authorized=False)
        raw = (json.dumps(meta, indent=2, sort_keys=True)+'\n').encode('ascii')
        (folder/'index.json').write_bytes(raw)
        require(not (ROOT/'trial').exists(), 'refuse to overwrite an earlier observation')
        folder.rename(ROOT/'trial')
    return len(records), len(shapes), len(holds), digest.hexdigest(), sha256(raw).hexdigest()
