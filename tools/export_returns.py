"""Private Ghidra 12.2 export recipe. Requires a pinned, unmodified W0 analysis.

Run inside the managed analysis backend. The caller owns the outer transaction;
finish it without saving. This correction is not part of the generic MCP fix.
"""
import csv
import hashlib
import json
from pathlib import Path
import runpy

IMAGE = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
FIX = '679a56dc47d6dc83463e47019a9e5b17e46574f847c446d956f0318cd64433ac'


def check(condition, why):
    if not condition:
        raise ValueError(why)


def classify_log(program):
    from ghidra.program.model.data import StringDataType
    from ghidra.program.model.symbol import SourceType

    address = program.getAddressFactory().getDefaultAddressSpace().getAddress
    listing = program.getListing()
    manager = program.getFunctionManager()
    conflict = address(0x676f6c)
    label = address(0x987034)
    refs = list(program.getReferenceManager().getReferencesTo(conflict))
    check(len(refs) == 1 and refs[0].getSource() == SourceType.DEFAULT and refs[0].getFromAddress() == label
          and refs[0].getReferenceType().isData(), 'not the sole inferred pointer')
    data = listing.getDefinedDataAt(label)
    check(data is not None and data.isPointer() and data.getValue() == conflict, 'unexpected data at log label')
    check(str(listing.getInstructionAt(address(0x7a3a76))) == 'PUSH 0x987034', 'expected argument reference to log')
    for off, mnemonic, width in ((0, 'LES', 3), (3, 'JLE', 2)):
        origin = conflict.add(off)
        ins = listing.getInstructionAt(origin)
        check(ins is not None and str(ins.getMnemonicString()) == mnemonic and ins.getLength() == width
              and manager.getFunctionContaining(origin) is None, 'changed or owned misaligned instruction')
        for loc in range(width):
            a = origin.add(loc)
            check(not any(sym.getSource() != SourceType.DEFAULT for sym in program.getSymbolTable().getSymbols(a)),
                  'non-default symbol within disputed bytes')
            if a != conflict:
                check(not list(program.getReferenceManager().getReferencesTo(a)), 'other incoming reference')
    listing.clearCodeUnits(label, label.add(3), False)
    string = listing.createData(label, StringDataType.dataType, 4)
    check(str(string.getValue()) == 'log', 'string label differs')
    listing.clearCodeUnits(conflict, conflict.add(4), False)


def recover_entries(program, root, directory):
    """Publish only corroborated roots. Existing function boundaries always win."""
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.program.disassemble import Disassembler
    from jpype import JArray, JByte
    from ghidra.program.model.address import AddressSet
    from ghidra.program.model.symbol import SourceType
    from ghidra.util.task import TaskMonitor
    from collections import Counter
    import struct

    listing, fm = program.getListing(), program.getFunctionManager()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    seeds = root / 'runs/sho-wave2-913311e/derived/coverage/seeds.tsv'
    check(hashlib.sha256(seeds.read_bytes()).hexdigest() ==
          '8a9cf16af0b4cf90f8099cfc6e174ede3cd4c9c02d031c752fa35143c4149b17', 'unknown seed inventory')
    with seeds.open(encoding='ascii') as src:
        candidates = {int(row['va'], 16): int(row['w1_size']) for row in csv.DictReader(src, delimiter='\t')
                      if row['status'] == 'span_proven'}
    # The two ranges are the arguments to _initterm_e and _initterm respectively.
    crt = set()
    for start, end, count in ((0x8a68d4, 0x8a68e0, 2), (0x8a4a48, 0x8a68d0, 1301)):
        data = JArray(JByte)(end - start)
        check(program.getMemory().getBytes(addr(start), data) == len(data), 'short CRT table')
        roots = {va for va, in struct.iter_unpack('<I', bytes(data)) if va}
        check(len(roots) == count, 'unexpected CRT inventory')
        crt.update(roots)
    block = program.getMemory().getBlock('.text')
    starts, allowed = AddressSet(), AddressSet()
    for va in sorted(crt | candidates.keys()):
        pc = addr(va)
        check(block.contains(pc), 'entry outside code')
        if listing.getInstructionContaining(pc) or listing.getDefinedDataContaining(pc) or fm.getFunctionContaining(pc):
            continue
        end = block.getEnd()
        for unit in (listing.getInstructionAfter(pc), listing.getDefinedDataAfter(pc)):
            if unit is not None and block.contains(unit.getMinAddress()):
                end = min(end, unit.getMinAddress().previous())
        if va not in crt:
            end = min(end, pc.add(candidates[va] - 1))
        starts.add(pc)
        allowed.addRange(pc, end)
    monitor = TaskMonitor.DUMMY
    decoded = Disassembler.getDisassembler(program, monitor, None).disassemble(starts, allowed, True)
    check(decoded.subtract(allowed).isEmpty(), 'disassembly outside corroborated ranges')
    outcomes = Counter()
    with (directory / 'recovered.tsv').open('w', encoding='ascii', newline='') as out:
        writer = csv.writer(out, delimiter='\t', lineterminator='\n')
        writer.writerow(['va', 'kind', 'disposition'])
        for va in sorted(crt) + sorted(candidates.keys() - crt):
            pc = addr(va)
            if fm.getFunctionAt(pc):
                result = 'existing'
            elif not listing.getInstructionAt(pc):
                result = 'unlisted'
            else:
                body = CreateFunctionCmd.getFunctionBody(program, pc, False, monitor)
                if not body.contains(pc) or fm.getFunctionsOverlapping(body).hasNext():
                    result = 'overlap'
                elif va not in crt and (body.getNumAddresses() != candidates[va] or body.getMinAddress() != pc
                                        or body.getNumAddressRanges() != 1):
                    result = 'unconfirmed_extent'
                else:
                    fm.createFunction(None, pc, body, SourceType.DEFAULT)
                    result = 'defined'
            kind = 'initializer' if va in crt else 'supplement'
            writer.writerow([hex(va), kind, result])
            outcomes[f'{kind}_{result}'] += 1
    check(all(fm.getFunctionAt(addr(va)) for va in crt), 'an initializer was not recovered')
    return dict(outcomes)


def extend_calls(program, root, directory):
    """Resolve only static, direct near calls corroborated by a named owner and x86 bytes."""
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.program.disassemble import Disassembler
    from ghidra.program.model.address import AddressSet
    from ghidra.program.model.symbol import SourceType
    from ghidra.util.task import TaskMonitor
    from collections import Counter, deque

    prior = root / 'runs/sho-bringup-913311e/generated/sites.tsv'
    with prior.open('rb') as data:
        check(hashlib.file_digest(data, 'sha256').hexdigest() ==
              '8d2b4eac64d5c39018acab053120ce5ec38c52b862f3644f55f682311d986b98', 'untrusted prior sites')
        data.seek(0)
        queue = deque(int(row.split(b'\t', 1)[0], 16) for row in data if b'\tcall-unresolved-entry' in row)
    listing, fm = program.getListing(), program.getFunctionManager()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    monitor = TaskMonitor.DUMMY
    disassembler = Disassembler.getDisassembler(program, monitor, None)
    text = program.getMemory().getBlock('.text')
    seen = set()
    outcomes = Counter()
    with (directory / 'resolved_calls.tsv').open('w', encoding='ascii', newline='') as out:
        writer = csv.writer(out, delimiter='\t', lineterminator='\n')
        writer.writerow(['caller', 'site', 'target', 'outcome'])
        while queue:
            caller = addr(queue.popleft())
            owner = fm.getFunctionContaining(caller)
            inst = listing.getInstructionAt(caller)
            if owner is None or inst is None or str(inst.getMnemonicString()) != 'CALL':
                continue
            code = bytes(inst.getBytes())
            if len(code) != 5 or code[0] != 0xe8:
                continue
            target = caller.getOffset() + 5 + int.from_bytes(code[1:], 'little', signed=True)
            if target in seen or not 0x401000 <= target < 0x8a37f7:
                continue
            pc = addr(target)
            check(list(inst.getDefaultFlows()) == [pc], 'direct edge disagrees with the encoding')
            seen.add(target)
            if fm.getFunctionAt(pc) is not None:
                continue
            if listing.getInstructionContaining(pc) is None and listing.getDefinedDataContaining(pc) is None:
                last = text.getEnd()
                for unit in (listing.getInstructionAfter(pc), listing.getDefinedDataAfter(pc)):
                    if unit is not None and text.contains(unit.getMinAddress()):
                        last = min(last, unit.getMinAddress().previous())
                limit = AddressSet(pc, last)
                decoded = disassembler.disassemble(pc, limit, True)
                check(decoded.subtract(limit).isEmpty(), 'recursive discovery outside gap')
            if listing.getInstructionAt(pc) is None:
                state = 'unlisted-or-interior'
            else:
                body = CreateFunctionCmd.getFunctionBody(program, pc, False, monitor)
                if not body.contains(pc) or fm.getFunctionsOverlapping(body).hasNext():
                    state = 'ownership-conflict'
                else:
                    fm.createFunction(None, pc, body, SourceType.DEFAULT)
                    queue.extend(int(i.getAddress().getOffset()) for i in listing.getInstructions(body, True)
                                 if i.getFlowType().isCall())
                    state = 'defined'
            writer.writerow([str(owner.getEntryPoint()), str(caller), str(pc), state])
            outcomes['direct_' + state] += 1
    return dict(outcomes)


def method_roots(path, expected_sha, read_word, known):
    """Read the separately reviewed proposal once. Neither words nor an address alone are grants."""
    raw = path.read_bytes()
    check(hashlib.sha256(raw).hexdigest() == expected_sha, 'unreviewed method proposals')
    rows = csv.DictReader(raw.decode('ascii').splitlines(), delimiter='\t')
    check(rows.fieldnames == ['entry', 'cell', 'run_start', 'run_end', 'known', 'reason'], 'bad method columns')
    prior, roots = 0, {}
    for row in rows:
        entry, cell, lo, hi = (int(row[key], 16) for key in ('entry', 'cell', 'run_start', 'run_end'))
        check(0x401000 <= entry < 0x8a37f7 and entry > prior and entry not in known, 'invalid or duplicate method')
        check(0x8a68e0 <= lo <= cell < hi <= 0xa0d000 and not ((lo | cell | hi) & 3) and
              8 <= hi - lo <= 4096 and row['reason'] and None not in row, 'invalid method witness interval')
        words = [read_word(va) for va in range(lo, hi, 4)]
        check(words[(cell - lo) // 4] == entry and all(0x401000 <= va < 0x8a37f7 for va in words),
              'table is not a run of code addresses')
        check(sum(va in known for va in words) == int(row['known']) > 0, 'missing method neighbors')
        roots[entry] = cell
        prior = entry
    check(roots, 'empty method proposal')
    return roots


def recover_methods(program, directory, expected_sha):
    """New ownership for existing instructions only. No disassembly or indirect-call permission."""
    from bisect import bisect_right
    from collections import Counter
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.program.model.symbol import SourceType
    from ghidra.util.task import TaskMonitor

    fm, listing = program.getFunctionManager(), program.getListing()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    memory = program.getMemory()
    ro = memory.getBlock('.rdata')
    check(ro.isRead() and not ro.isWrite() and not ro.isExecute(), 'wrong read-only table protection')
    known = {int(fn.getEntryPoint().getOffset()) for fn in fm.getFunctions(True)}
    check(len(known) == 34054 and listing.getNumInstructions() == 1422697, 'method input is not W6')

    def word(va):
        check(ro.contains(addr(va)) and ro.contains(addr(va + 3)), 'method cell outside .rdata')
        return int(memory.getInt(addr(va)))

    roots = method_roots(directory.parent / 'proposed.tsv', expected_sha, word, known)
    starts = list(roots)
    totals = Counter()
    with (directory / 'method_outcomes.tsv').open('w', encoding='ascii', newline='') as sink:
        writer = csv.writer(sink, delimiter='\t', lineterminator='\n')
        writer.writerow(['entry', 'cell', 'outcome'])
        for entry, cell in roots.items():
            pc = addr(entry)
            check(listing.getInstructionAt(pc) is not None, 'method entry lacks original instruction')
            check(fm.getFunctionContaining(pc) is None, 'method is inside an existing owner')
            body = CreateFunctionCmd.getFunctionBody(program, pc, False, TaskMonitor.DUMMY)
            following = bisect_right(starts, entry)
            end = int(body.getMaxAddress().getOffset()) if body.contains(pc) else entry
            if (not body.contains(pc) or body.getMinAddress() != pc or body.getNumAddressRanges() != 1
                    or fm.getFunctionsOverlapping(body).hasNext()):
                result = 'conflict-or-split-tail'
            elif following < len(starts) and starts[following] <= end:
                result = 'shared-with-other-root'
            elif sum(i.getLength() for i in listing.getInstructions(body, True)) != body.getNumAddresses():
                result = 'incomplete-listing'
            else:
                function = fm.createFunction(None, pc, body, SourceType.DEFAULT)
                check(not function.isThunk() and function.getBody().hasSameAddresses(body), 'method body changed')
                result = 'defined'
            totals['method_' + result] += 1
            writer.writerow([hex(entry), hex(cell), result])
    check(listing.getNumInstructions() == 1422697 and totals['method_defined'], 'no stable methods')
    return dict(totals)


def export(program, helper, destination, *, include_initializers=False, resolve_calls=False, methods_sha256=None):
    from ghidra.util.task import TaskMonitor

    check(str(program.getExecutableSHA256()) == IMAGE and program.getListing().getNumInstructions() == 1393472,
          'wrong program or baseline')
    check(hashlib.sha256(Path(helper).read_bytes()).hexdigest() == FIX, 'unreviewed MCP helper')
    directory = Path(destination)
    directory.mkdir(exist_ok=False, parents=True)
    fm = program.getFunctionManager()
    listing = program.getListing()
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    before = {str(fn.getName()) for fn in fm.getExternalFunctions() if fn.hasNoReturn()}
    repair = runpy.run_path(str(helper))['repair_crt_returns']
    tx = program.startTransaction('Export recovered return sites without editing the base analysis')
    try:
        thunk = addr(0x694fc6)

        def call_sites():
            return {r.getFromAddress() for r in program.getReferenceManager().getReferencesTo(thunk)
                    if r.getReferenceType().isCall()}

        original = call_sites()
        classify_log(program)
        calls, callers = repair(program, TaskMonitor.DUMMY)
        check((calls, callers) == (4082, 3400) and repair(program, TaskMonitor.DUMMY) == (0, 0), 'unexpected repair coverage')
        check({str(fn.getName()) for fn in fm.getExternalFunctions() if fn.hasNoReturn()} == before - {'operator_delete'},
              'unrelated import changed')
        sites = call_sites()
        decoded = sum(listing.getInstructionAt(a).getFallThrough() == a.add(5)
                      and listing.getInstructionAt(a.add(5)) is not None for a in sites)
        check(len(original) == calls and original <= sites and decoded == len(sites), 'missing caller continuations')
        owner = fm.getFunctionAt(addr(0x676f00))
        check(owner.getBody().contains(addr(0x676f82)) and str(listing.getInstructionAt(addr(0x676f6b))) == 'ADD ESP,0x4',
              'misaligned continuation not repaired')
        for entry, head in ((0x40c630, 0x40c670), (0x590cb0, 0x590cd0)):
            check(fm.getFunctionAt(addr(entry)).getBody().contains(addr(head)), 'loop header still detached')
        home = Path(__file__).resolve().parents[1]
        extra = recover_entries(program, home, directory) if include_initializers or resolve_calls else {}
        if resolve_calls:
            extra.update(extend_calls(program, home, directory))
        if methods_sha256 is not None:
            check(resolve_calls, 'methods require the W6 direct-call repair')
            extra.update(recover_methods(program, directory, methods_sha256))
        table = directory / 'functions.tsv'
        count = 0
        with table.open('w', encoding='utf-8', newline='') as out:
            writer = csv.writer(out, delimiter='\t', lineterminator='\n')
            writer.writerow(['entry_va', 'name', 'thunk', 'name_source', 'body_byte_count', 'inclusive_ranges'])
            for f in fm.getFunctions(True):
                body = f.getBody()
                spans = ';'.join(f'{r.getMinAddress()}-{r.getMaxAddress()}' for r in body.getAddressRanges())
                writer.writerow([str(f.getEntryPoint()), str(f.getName()), int(f.isThunk()), str(f.getSymbol().getSource()),
                                 int(body.getNumAddresses()), spans])
                count += 1
        root = Path(__file__).resolve().parent
        stats = runpy.run_path(str(root / 'ghidra_listing.py'))['export'](program, directory / 'indexed')
        result = {'sha256': IMAGE, 'helper_sha256': FIX, 'functions_sha256': hashlib.sha256(table.read_bytes()).hexdigest(),
                  'internal_entries': count, 'export': stats['export'], 'sites': calls, 'callers': callers, 'decoded_resume': decoded,
                  'additional_calls': len(sites - original), 'instruction_sha256': stats['artifacts']['sho.text.jsonl.gz'],
                  'local_correction': 'ASCII log at 0x987034, not a code pointer to 0x676f6c', 'other_noreturn': sorted(before - {'operator_delete'})}
        if extra:
            result['additional_entries'] = extra
        if methods_sha256 is not None:
            check(stats['artifacts']['sho.text.jsonl.gz'] ==
                  'fc24984f78bf2903ea1a36d38a62c4bd5de8c055fe6f6bd407a11dd1940b6f5a', 'method listing changed')
            result['method_proposals_sha256'] = methods_sha256
        (directory / 'repair.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
        return result
    finally:
        program.endTransaction(tx, False)
