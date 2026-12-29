"""Reconcile shutdown proposals with the untouched analysis. Metadata only.

Use PROFILE.collect(program, destination, reviewed_sha256, qualify), then PROFILE.publish(program, result)
in a second managed Ghidra request, after the outer transaction has ended.
Only the two-instruction bodies in the proposal are queried. No new bytes are
listed, no existing owner is recomputed, and no callback becomes callable.
"""
import csv
import io

from listing.owner_overlay import Overlay, RUNS, require


PROFILE = Overlay('shutdown', RUNS / 'sho-methods-913311e/approved/export',
                  'c09f51c817ecc91df5a06f6199f1b19700f0ddcf1c6512be8c2cbde896ca868b',
                  'a820a43a4e588ba300b189683c13441d8c74dd0966e5c24a5b11628aebfcdd15')
COLUMNS = ['entry', 'root', 'push', 'registration_call', 'end_exclusive', 'reason']
TAIL = 'registered_direct_tail'
PLAIN = 'registered_plain_return'


def proposals(raw, known, read):
    rows = csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')
    require(rows.fieldnames == COLUMNS, 'wrong shutdown manifest')
    last = 0
    entries = {}
    for row in rows:
        start, root, push, call, end = (int(row[key], 16) for key in COLUMNS[:-1])
        kind = row['reason']
        require(None not in row and kind in (TAIL, PLAIN), 'unsupported shutdown shape')
        require(0x401000 <= start < end <= 0x8a37f7 and start >= last and start not in known and
                end - start == (10 if kind == TAIL else 11), 'disputed shutdown extent')
        require(root in known and root <= push and push + 5 <= call < 0x8a37f3, 'missing initializer')
        # The independent proposal verifier checks the corresponding IR and
        # owner through every intervening absolute store. Recheck the bytes in
        # this database, not just the image used to produce that proposal.
        require(read(push, 5) == b'\x68' + start.to_bytes(4, 'little'), 'wrong registered argument')
        require(read(call, 5) == b'\xe8' + (0x694c8c - call - 5).to_bytes(4, 'little', signed=True),
                'not the registration call')
        data = read(start, end - start)
        if kind == TAIL:
            target = end + int.from_bytes(data[6:], 'little', signed=True)
            require(data[0] == 0xb9 and data[5] == 0xe9 and target in known, 'unqualified direct tail')
            split = 5
        else:
            require(data[:2] == b'\xc7\x05' and data[-1] == 0xc3, 'unqualified return')
            split = 10
        entries[start] = (start + split, end, data)
        last = end
    require(entries, 'empty shutdown proposal')
    return entries


def qualify(program, raw, known):
    from jpype import JArray, JByte

    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    memory = program.getMemory()

    def read(va, size):
        data = JArray(JByte)(size)
        require(memory.getBytes(addr(va), data) == size, 'incomplete database read')
        return bytes(data)

    return {start: ((start, (data[:split-start], data[split-start:])),)
            for start, (split, _, data) in proposals(raw, known, read).items()}
