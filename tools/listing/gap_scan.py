"""Bounded static Ghidra export for named code gaps. No existing code or data is cleared.

Collect in a rolled-back managed request. Publish in a second request only
if the original listing and every previously vacant range are still intact.
The trial is evidence, not a grant to add instructions or owners.
"""
import csv
import hashlib
import io
import json
import struct
from pathlib import Path

from listing.owner_overlay import IMAGE, RUNS, original, pinned, require

BASE = 0x400000
ROOT = RUNS / 'sho-gap-methods-913311e'
SEEDS = '77b4dcdec2d24f6ce6af7f0ea3e14d5faf2c14579158f0778c26548f0bd2460f'
GAPS = '2a2a6b047ccc9b3c2fd4cea52257c0690393c09d92de3f1a981b073511b02b87'


def windows(seed_bytes, gap_bytes, image):
    def rows(raw):
        return csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')
    gaps = {(int(r['start'], 16), int(r['end_exclusive'], 16)) for r in rows(gap_bytes)}
    previous = 0
    for row in rows(seed_bytes):
        entry, limit, first, end = (int(row[key], 16) for key in ('entry', 'limit', 'gap', 'end'))
        require((first, end) in gaps and previous <= entry and first <= entry < limit <= end and
                0x401000 <= first and end <= 0x8a37f7, 'unlisted window overlap or escape')
        for field in row['cells'].split(','):
            cell = int(field, 16)
            require(cell % 4 == 0 and 0x8a4000 <= cell <= BASE+len(image)-4 and
                    struct.unpack_from('<I', image, cell-BASE)[0] == entry, 'changed method cell')
        yield entry, limit
        previous = limit


def packet(program, item):
    from ghidra.program.model.pcode import PcodeOp
    listing = program.getAddressFactory()
    widths, ops = bytearray(), []

    def node(v):
        if v is None:
            return None
        return [str(v.getAddress().getAddressSpace().getName()), int(v.getOffset()) & ((1 << 64)-1), int(v.getSize())]

    for op in item.getPcode():
        inputs = [node(v) for v in op.getInputs()]
        if op.getOpcode() in (PcodeOp.LOAD, PcodeOp.STORE):
            selector = op.getInput(0)
            require(selector.isConstant() and 0 < selector.getSize() <= 8, 'invalid selector')
            space = listing.getAddressSpace(int(selector.getOffset()))
            require(space is not None, 'unknown address space')
            inputs[0] = ['space', str(space.getName()), 0]
            widths.append(selector.getSize())
        ops.append([str(op.getMnemonic()), node(op.getOutput()), inputs])
    pc = int(item.getAddress().getOffset())
    return [pc, int(item.getLength()), str(item.getMnemonicString()), ops], widths.hex(), bytes(item.getBytes()).hex()


def vacant(program, interval):
    listing = program.getListing()
    return (not listing.getInstructions(interval, True).hasNext() and
            not listing.getDefinedData(interval, True).hasNext() and
            not program.getFunctionManager().getFunctionsOverlapping(interval).hasNext())


def collect(program):
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    gaps = pinned(RUNS / 'sho-backward-methods-913311e/generated/gaps.tsv', GAPS)
    bounds = dict(windows(pinned(ROOT / 'seeds.tsv', SEEDS), gaps, image))
    return scan(program, image, bounds, SEEDS, GAPS)


def scan(program, image, windows_by_entry, seeds_sha, gaps_sha):
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.program.disassemble import Disassembler
    from ghidra.program.model.address import AddressSet
    from ghidra.util.task import TaskMonitor

    original(program)
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    listing = program.getListing()
    held, bounds, records = {}, {}, {}
    checked = AddressSet()
    tx = program.startTransaction('Inspect named, undefined instruction windows without saving')
    try:
        monitor = TaskMonitor.DUMMY
        decoder = Disassembler.getDisassembler(program, monitor, None)
        for start, end in windows_by_entry.items():
            pc = addr(start)
            interval = AddressSet(pc, addr(end-1))
            if (listing.getInstructionContaining(pc) or listing.getDefinedDataContaining(pc) or
                    not vacant(program, interval)):
                held[hex(start)] = 'prior code, data or owner'
                continue
            checked.add(interval)
            fresh = decoder.disassemble(AddressSet(pc), interval, True)
            require(fresh.subtract(interval).isEmpty(), 'decode escaped the named gap')
            if not listing.getInstructionAt(pc):
                held[hex(start)] = 'no instruction at entry'
                continue
            body = CreateFunctionCmd.getFunctionBody(program, pc, False, monitor)
            spans = [[int(r.getMinAddress().getOffset()), int(r.getMaxAddress().getOffset())+1]
                     for r in body.getAddressRanges()]
            bounds[hex(start)] = {'ranges': spans, 'contained': bool(interval.contains(body)),
                                  'complete': bool(body.hasSameAddresses(fresh))}
            for item in listing.getInstructions(interval, True):
                row, widths, raw = packet(program, item)
                at, length = row[:2]
                require(at not in records and start <= at < at+length <= end and
                        image[at-BASE:at-BASE+length].hex() == raw, 'decoded bytes differ or overlap')
                records[at] = [start, row, widths, raw]
    finally:
        program.endTransaction(tx, False)
    return checked, held, bounds, records, seeds_sha, gaps_sha


def publish(program, result, destination):
    original(program)
    checked, held, bounds, records, seeds_sha, gaps_sha = result
    require(vacant(program, checked), 'temporary listing did not roll back')
    directory = Path(destination)
    directory.mkdir(exist_ok=False)
    payload = directory / 'packets.jsonl'
    digest = hashlib.sha256()
    with payload.open('xb') as out:
        for pc in sorted(records):
            data = (json.dumps(records[pc], separators=(',', ':')) + '\n').encode('ascii')
            out.write(data)
            digest.update(data)
    summary = dict(seeds=seeds_sha, gaps=gaps_sha, image=IMAGE, packets=digest.hexdigest(), held=held, bodies=bounds,
                   rows=len(records), authorized=False, rollback_verified=True)
    (directory / 'index.json').write_text(json.dumps(summary, indent=2, sort_keys=True)+'\n', encoding='ascii', newline='\n')
    return summary['packets'], len(bounds), len(held), len(records)
