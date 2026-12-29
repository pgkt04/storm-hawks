"""Negative controls on tiny metadata records, never guest operations."""
from collections import defaultdict
from itertools import combinations
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check as c


refused = 0


def reject(fn, *args):
    global refused
    try:
        fn(*args)
    except ValueError:
        refused += 1
    else:
        raise AssertionError((fn.__name__, args))


def main():
    raw = c.pinned(Path(__file__).with_name('proposed.tsv'),
                   '684609313943aacee6b246bbd3a9ee35be140ba871d7c6253a3601b4816a1df5')
    sem = raw[len(c.HEADER):].splitlines(True)
    mutex = [c.line(o, cell, e, c.MUT) for _, o, cell, e in c.MUTEX]
    variants = sem+mutex
    for n in range(5):
        for subset in combinations(variants, n):
            got = c.approval(c.HEADER+b''.join(subset))
            expected = {int(r.split(b'\t')[0], 0): r.split(b'\t')[4].decode() for r in subset}
            c.require(got == expected, 'unsigned companion selected')
    for bad in (raw[:-1], raw+b'\n', raw.replace(b'\n', b'\r\n'), raw+sem[0],
                c.HEADER+sem[1]+sem[0], raw.replace(b'0x89725b', b'0x45cbc3'),
                raw.replace(b'0x89728b', b'0x88e866'), raw.replace(b'0x89725b', b'0x089725b'),
                raw.replace(b'0x897250', b'0x897280'), raw.replace(b'0x897261', b'0x897266'),
                raw.replace(b'0x8a40b0', b'0x8a40fc'), raw.replace(b'semaphore_create', b'mutex_create'),
                raw.replace(b'0x897266', b'0x897267'), raw.replace(b'0xa67558', b'0xa6755c'),
                raw.replace(b'0x89726b', b'0x89729b'), raw.replace(b'0x8a1340', b'0x8a1350'),
                raw.replace(b'0x8a1346', b'0x8a134c'), raw+mutex[0].replace(b'0x8a2b6d', b'0x8a2b46')):
        reject(c.approval, bad)
    c.distinct([32], [36, 40], 36, 44)
    for new in ([32], [33], [37], [44], [36, 36], [40, 40]):
        reject(c.distinct, [32], new, 36, 44)
    reject(c.distinct, [40], [40], 36, 44)
    for pc in c.PROTECTED:
        reject(c.no_ingress, (0x100, pc))
    c.no_ingress((0x89724f, 0x897272, 0x8a135d))
    # A direct operand label with the wrong source, width, interior byte or
    # exposure as a constant may not be classified as a full save.
    for role, addr, width, src in [('ram', 0xa67558, 4, 8), ('ram', 0xa6755c, 1, 0),
                                   ('ram', 0xa67559, 4, 0), ('const', 0xa67558, 4, 0),
                                   ('ram', 0xa67554, 4, 0)]:
        record = [1000, 5, 'MOV', [['COPY', [role, addr, width], [['register', src, width]]]]]
        b = (json.dumps(record, separators=(',', ':'))+'\n').encode()
        reject(c.literal_census, b, defaultdict(list), defaultdict(list), set())
    hdr = b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
    first = b'0x100\t6\t4\t0x90\tCALL\tstop\t\timport:KERNEL32.dll!CreateSemaphoreA\n'
    last = b'0x200\t6\t4\t0x190\tCALL\tstop\t\timport:KERNEL32.dll!CloseHandle\n'
    ledger = hdr+first+last
    now = hdr+b'0x100\t6\t4\t0x90\tCALL\tservice\t\t\n'+last
    c.require(c.overlay(ledger, {0x100: c.SEM}) == c.digest(now), 'ledger changed other sites')
    for bad in ({0x100: c.MUT}, {0x100: c.SEM, 0x200: c.SEM}, {0x110: c.SEM}, {0x100: 'matrix_product'}):
        reject(c.overlay, ledger, bad)
    for bad in (first.replace(b'\t6\t', b'\t5\t'), first.replace(b'\t4\t', b'\t3\t'),
                first.replace(b'0x90', b''), first.replace(b'\tstop\t', b'\tservice\t')):
        reject(c.overlay, hdr+bad+last, {0x100: c.SEM})
    svc = b'va\tservice\timport\n0x100\tsemaphore_create\tKERNEL32.dll!CreateSemaphoreA\n'
    reject(c.service_rows, svc + svc.splitlines(True)[1])
    reject(c.service_rows, svc[:-1])
    reject(c.unique, [('sites.tsv', 'a'), ('sites.tsv', 'b')])
    print('PASS 16 signed subset projections;', refused, 'negative controls, including',
          len(c.PROTECTED), 'individual byte ingress targets')


if __name__ == '__main__':
    main()
