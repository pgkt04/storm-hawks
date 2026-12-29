"""Stage exact listed function bodies; publish metadata only after database rollback."""
import csv
from dataclasses import dataclass
import hashlib
import io
import json
import os
from pathlib import Path
from tempfile import TemporaryDirectory


RUNS = Path(__file__).resolve().parents[2] / 'runs'
IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
INDEX = 'f4b1e4c2841d2c0109da733a18b7af217058ae1225cc90df31ba1d2d2139d4db'


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def pinned(path, expected):
    data = path.read_bytes()
    require(hashlib.sha256(data).hexdigest() == expected, f'unreviewed artifact: {path.name}')
    return data


def original(program):
    require(not program.isChanged() and str(program.getExecutableSHA256()) == IMAGE and
            program.getListing().getNumInstructions() == 1393472, 'wrong analysis baseline')


def components(entry, fragments):
    """Sorted, disjoint fragments with a true instruction start at the entry."""
    ranges, previous, found = [], 0, False
    for start, instructions in fragments:
        require(start > previous and instructions, 'empty, touching or overlapping fragments')
        end = start
        for raw in instructions:
            require(0 < len(raw) <= 15, 'empty or oversized instruction')
            found |= entry == end
            end += len(raw)
        require(0x401000 <= start < end <= 0x8a37f7, 'fragment outside text')
        ranges.append((start, end))
        previous = end
    require(found, 'entry is not an instruction start')
    return ranges


def recover(program, candidates):
    """Confirm exactly the proposed bytes, without absorbing padding or clipping a tail."""
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.program.model.address import AddressSet
    from ghidra.program.model.symbol import SourceType
    from ghidra.util.task import TaskMonitor

    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    fm, listing = program.getFunctionManager(), program.getListing()
    accepted, held = {}, {}
    tx = program.startTransaction('Check exact listed owner extents without saving')
    try:
        for start, fragments in candidates.items():
            pc = addr(start)
            ranges = components(start, fragments)
            expected = AddressSet()
            for (first, instructions), (_, end) in zip(fragments, ranges, strict=True):
                expected.addRange(addr(first), addr(end-1))
                cursor = first
                for raw in instructions:
                    item = listing.getInstructionAt(addr(cursor))
                    if item is None:
                        held[hex(start)] = 'not in original listing'
                        break
                    require(bytes(item.getBytes()) == raw, 'disagreed instruction boundaries')
                    cursor += len(raw)
            if hex(start) in held:
                continue
            body = CreateFunctionCmd.getFunctionBody(program, pc, False, TaskMonitor.DUMMY)
            if not body.hasSameAddresses(expected) or fm.getFunctionsOverlapping(body).hasNext():
                held[hex(start)] = 'body conflict'
                continue
            function = fm.createFunction(None, pc, body, SourceType.DEFAULT)
            require(not function.isThunk() and function.getBody().hasSameAddresses(body), 'unexpected alias')
            record = io.StringIO()
            csv.writer(record, delimiter='\t', lineterminator='\n').writerow([
                str(function.getEntryPoint()), str(function.getName()), 0, str(function.getSymbol().getSource()),
                int(body.getNumAddresses()), ';'.join(f'{lo:08x}-{hi-1:08x}' for lo, hi in ranges)])
            accepted[start] = record.getvalue().encode('utf-8')
    finally:
        program.endTransaction(tx, False)
    return accepted, held


@dataclass(frozen=True)
class Overlay:
    stage: str
    prior: Path
    owners: str
    repair: str

    def collect(self, program, destination, reviewed_sha256, qualify):
        original(program)
        directory = Path(destination)
        require(not os.path.lexists(directory), 'use a fresh export directory')
        raw = pinned(directory.parent / 'proposed.tsv', reviewed_sha256)
        header, *rows = pinned(self.prior / 'functions.tsv', self.owners).splitlines(keepends=True)
        known = {int(row.partition(b'\t')[0], 16): row for row in rows}
        report = json.loads(pinned(self.prior / 'repair.json', self.repair))
        index = json.loads(pinned(self.prior / 'indexed/index.json', INDEX))
        require(len(known) == len(rows) == report['internal_entries'] and report['functions_sha256'] == self.owners,
                'parent metadata mismatch')
        candidates = qualify(program, raw, known)
        require(known.keys().isdisjoint(candidates), 'existing owner proposed')
        added, held = recover(program, candidates)
        require(added, 'no new owners')
        return directory, reviewed_sha256, header, known, report, index, added, held

    def publish(self, program, result):
        # The managed outer transaction must have finished in a prior request.
        original(program)
        directory, reviewed_sha256, header, known, report, index, added, held = result
        fm = program.getFunctionManager()
        addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
        require(all(fm.getFunctionAt(addr(va)) is None for va in added), 'original analysis did not roll back')
        pinned(directory.parent / 'proposed.tsv', reviewed_sha256)
        require(report['functions_sha256'] == self.owners, 'wrong parent for staged projection')
        known.update(added)
        table = header + b''.join(known[key] for key in sorted(known))
        report['internal_entries'] = len(known)
        report['functions_sha256'] = hashlib.sha256(table).hexdigest()
        report['additional_entries'][self.stage + '_defined'] = len(added)
        review = {'prior_map': self.owners, 'proposed_sha256': reviewed_sha256,
                  'held': held, 'dispatch_authorized': False}
        report[self.stage + '_review'] = review
        with TemporaryDirectory(dir=directory.parent) as tmp:
            out = Path(tmp) / 'export'
            (out / 'indexed').mkdir(parents=True)
            for name, digest in index['artifacts'].items():
                path = self.prior / 'indexed' / name
                with path.open('rb') as stream:
                    require(hashlib.file_digest(stream, 'sha256').hexdigest() == digest, 'listing mismatch')
                os.link(path, out / 'indexed' / name)
            pinned(self.prior / 'indexed/index.json', INDEX)
            os.link(self.prior / 'indexed/index.json', out / 'indexed/index.json')
            (out / 'functions.tsv').write_bytes(table)
            (out / 'repair.json').write_text(json.dumps(report, indent=2) + '\n', encoding='ascii', newline='\n')
            out.rename(directory)
        return review | {'added': len(added), 'total': len(known), 'map': report['functions_sha256']}
