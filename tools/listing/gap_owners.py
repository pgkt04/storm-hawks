"""Confirm selected gap packets in an unsaved Ghidra transaction, then publish metadata.

Call collect(program), then publish(program, stage) in a separate managed
request. Never replace earlier instructions, owners, or selector sidecars.
"""
import csv
import hashlib
import io
import json

from lift import gap_packets
from listing.gap_scan import BASE, ROOT, packet, vacant
from listing.owner_overlay import IMAGE, RUNS, Overlay, original, pinned, require


PROFILE = Overlay('gap', RUNS / 'sho-player-method-913311e/export',
                  '662ed88b2f23a4bd029f3ca6bdf38c6ff73d803d1e8c41dbb8cec33de142f25c',
                  'f55767869cd0e33dc80bf89a8c1e13c1ab3cd33764474bc5fb8ba85b3f9718d2')
PROPOSAL = '70b600111846cff7e3b1849e49d911413c8178750607f093513853b24e471b38'
PREFLIGHT = 'ddf727bfb70dfc23ba90c85ec6e9c89083bdc6be4e77e3e709a8c4c8a535d9ba'


def collect(program):
    from ghidra.program.disassemble import Disassembler
    from ghidra.program.model.address import AddressSet
    from ghidra.util.task import TaskMonitor

    original(program)
    review = json.loads(pinned(ROOT / 'checks/preflight.json', PREFLIGHT))
    require(review['baseline_owners'] == PROFILE.owners and review['proposal_sha256'] == PROPOSAL and
            not review['approval'] and not review['effects_added'] and not review['old_rows_changed'], 'wrong gap review')
    source = RUNS.parent / review['baseline'] / 'generated/sites.tsv'
    with source.open('rb') as f:
        require(hashlib.file_digest(f, 'sha256').hexdigest() == review['sites_sha256'], 'wrong baseline ledger')
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    address = program.getAddressFactory().getDefaultAddressSpace().getAddress
    listing = program.getListing()
    scanned = AddressSet()
    decoder = Disassembler.getDisassembler(program, TaskMonitor.DUMMY, None)
    counts = dict(instructions=0, decoded_bytes=0, ops=0, empty_ops=0)

    def qualify(program, raw, known):
        expected = iter(gap_packets.load(ROOT, raw, PROPOSAL, image))
        candidates = {}
        for row in csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t'):
            entry = int(row['entry'], 16)
            require(entry not in known, 'existing function at supplemental entry')
            allowed, fragments = AddressSet(), []
            for span in row['ranges'].split(';'):
                start, last = (int(x, 16) for x in span.split('-'))
                require(not listing.getInstructionContaining(address(start)) and
                        not listing.getDefinedDataContaining(address(start)), 'occupied first byte')
                allowed.addRange(address(start), address(last))
                fragments.append((start, []))
            require(vacant(program, allowed), 'existing code or data in supplementary range')
            actual = decoder.disassemble(AddressSet(address(entry)), allowed, True)
            require(actual.hasSameAddresses(allowed), 'static disassembly disagrees with the selected extent')
            scanned.add(actual)
            part = 0
            for item in listing.getInstructions(allowed, True):
                ins, widths, raw_hex = packet(program, item)
                pc, size, _, ops = ins
                line = json.dumps(ins, separators=(',', ':')).encode('ascii') + b'\n'
                require(next(expected, None) == (pc, line, bytes.fromhex(widths)), 'new typed record disagrees with trial')
                data = image[pc-BASE:pc-BASE+size]
                require(raw_hex == data.hex(), 'new original instruction bytes disagree')
                if part+1 < len(fragments) and fragments[part+1][0] == pc:
                    part += 1
                fragments[part][1].append(data)
                counts['instructions'] += 1
                counts['decoded_bytes'] += size
                counts['ops'] += len(ops)
                counts['empty_ops'] += not ops
            candidates[entry] = fragments
        require(next(expected, None) is None and list(map(hex, candidates)) == review['eligible'], 'incomplete overlay')
        return candidates

    tx = program.startTransaction('Compare bounded registered method bodies without saving')
    try:
        stage = PROFILE.collect(program, ROOT / 'export', PROPOSAL, qualify)
        report, added, held = stage[4], stage[6], stage[7]
        require(not held and len(added) == len(review['eligible']), 'Ghidra did not confirm the exact signed set')
        expected = review['supplement']
        require((counts['instructions'], counts['ops'], counts['decoded_bytes']) ==
                (expected['rows'], expected['ops'], expected['bytes']), 'supplement totals')
        report['supplement'] = {'counts': counts, 'packets': gap_packets.PACKETS_SHA, 'proposal': PROPOSAL}
        for key, n in counts.items():
            report['export'][key] += n
        return scanned, stage
    finally:
        program.endTransaction(tx, False)


def publish(program, result):
    original(program)
    scanned, stage = result
    require(vacant(program, scanned), 'temporary packet listing survived transaction')
    return PROFILE.publish(program, stage)
