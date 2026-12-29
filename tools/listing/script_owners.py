"""Check a reviewed subset of literal getter registrations against the untouched listing.

In separate managed requests: PROFILE.collect(program, destination, PROPOSAL, qualify),
then PROFILE.publish(program, result). No new instructions or script dispatch.
"""
import csv
import hashlib
import io
import json

from listing.owner_overlay import IMAGE, Overlay, RUNS, pinned, require

PROFILE = Overlay('script', RUNS / 'sho-shutdown-913311e/export',
                  '77a2c180559b306e4f9a2ab7d7868cfa2be2a86d53078974cef1fb019e21d9bc',
                  '1abfe43cbc030b1e848be198cce1ce9fd448170ff50d25b68f00326332cac8a6')
PROPOSAL = '7661256bc2bdfaa731b28d04382c5febfb74b61d5c96310f01e250d2afddf2d0'
PREFLIGHT = 'c693d4582f8dc7e6d1991261ca41839bec0d2feca1afd2065e8ce054c8252f03'
SITES = '2b0dcb7e8b173484efd237777bdd7c25e403e8a9c4f037e313feb3b01f33fd13'
COLUMNS = ['entry', 'end_exclusive', 'role', 'witness', 'owner']


def claims(raw, known, instruction):
    rows = csv.DictReader(io.StringIO(raw.decode('ascii')), delimiter='\t')
    require(rows.fieldnames == COLUMNS, 'wrong script owner manifest')
    extents, writers = {}, {}
    last = 0
    for row in rows:
        require(None not in row and row['role'] == 'getter', 'not a getter')
        a, z, w, parent = (int(row[k], 16) for k in ('entry', 'end_exclusive', 'witness', 'owner'))
        require(0x401000 <= a < z <= 0x8a37f7 and a >= last and a % 16 == 0 and a not in known,
                'conflicting script extent')
        require(parent in known and parent <= w and w not in writers, 'missing or duplicate writer')
        data = instruction(w)
        require(len(data) == 5 and 0xb8 <= data[0] <= 0xbf and data[1:] == a.to_bytes(4, 'little'),
                'wrong getter literal')
        extents[a], writers[w] = z, parent
        last = z
    require(extents, 'empty script proposal')
    return extents, writers


def tiles(extents, writers, sites, read):
    """Take instruction boundaries from the old ledger, never from guessed function ends."""
    pending = iter(extents.items())
    start, end = next(pending)
    cursor, result, body = start, {}, []
    witnesses = {hex(pc).encode('ascii'): hex(parent).encode('ascii') for pc, parent in writers.items()}
    need_at = hex(cursor).encode('ascii')
    for line in sites:
        va = line[:line.index(b'\t')]
        if va in witnesses:
            _, size, _, owner, form, kind, _, _ = line.split(b'\t')
            require((size, owner, form, kind) == (b'5', witnesses.pop(va), b'MOV', b'native'), 'writer site changed')
        if va != need_at:
            continue
        _, size, _, owner, form, kind, _, reason = line.rstrip(b'\n').split(b'\t')
        n = int(size)
        require(not owner and 0 < n <= 15 and cursor + n <= end, 'disputed getter instruction')
        require(kind in (b'native', b'branch', b'ret') or
                (form, kind, reason) == (b'CALL', b'stop', b'call-unowned-resume'), 'unexpected getter operation')
        body.append(read(cursor, n))
        require(len(body[-1]) == n, 'incomplete bytes')
        cursor += n
        if cursor == end:
            require((form, kind) == (b'RET', b'ret'), 'non-returning getter boundary')
            result[start] = body
            start, end = next(pending, (0, 0))
            cursor, body = start, []
        need_at = hex(cursor).encode('ascii')
    require(not witnesses and result.keys() == extents.keys(), 'unlisted getter or writer')
    return result


def qualify(program, raw, known):
    check = json.loads(pinned(RUNS / 'sho-script-owners-913311e/checks/preflight.json', PREFLIGHT))
    require(check['status'] == 'no-listed-hazard' and not check['findings'] and check['sites_sha256'] == SITES and
            check['proposal_sha256'] == PROPOSAL == hashlib.sha256(raw).hexdigest(), 'unreviewed getter set')
    addr = program.getAddressFactory().getDefaultAddressSpace().getAddress
    listing = program.getListing()

    def instruction(va):
        item = listing.getInstructionAt(addr(va))
        require(item is not None, 'missing literal instruction')
        return bytes(item.getBytes())

    extents, writers = claims(raw, known, instruction)
    require({hex(k): hex(v) for k, v in extents.items()} ==
            {k: v['end'] for k, v in check['records'].items()}, 'preflight coverage')
    image = pinned(RUNS.parent / 'Storm Hawks Sky Race/dev/game/sho.exe', IMAGE)
    sites = RUNS / 'sho-app-edges-913311e/generated/sites.tsv'
    with sites.open('rb') as f:
        require(hashlib.file_digest(f, 'sha256').hexdigest() == SITES, 'changed baseline ledger')
        f.seek(0)
        bodies = tiles(extents, writers, f, lambda pc, n: image[pc - 0x400000:pc - 0x400000 + n])
    return {start: ((start, instructions),) for start, instructions in bodies.items()}
