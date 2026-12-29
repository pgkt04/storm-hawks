"""Negative controls for boot_files.py: in-memory alterations of inert evidence, nothing executed."""
import copy
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import boot_files as bf  # noqa: E402

REPO = Path(sys.argv.pop(1)) if len(sys.argv) > 1 and not sys.argv[1].startswith('-') else Path('.')
FSEEK, FTELL, FREAD, FCLOSE, FOPEN = 0x8a464c, 0x8a4610, 0x8a463c, 0x8a4644, 0x8a4640
base = None


def setUpModule():
    global base
    base = bf.Evidence(REPO)


def altered():
    e = copy.copy(base)
    e.patch, e.rows, e.sites, e.ranges, e.slots = {}, dict(e.rows), dict(e.sites), dict(e.ranges), dict(e.slots)
    return e


def write(e, va, raw):
    e.patch.update({va + i: b for i, b in enumerate(raw)})


def swap(e, va, old, new):
    """Replace one operand everywhere in one P-Code row."""
    count = 0

    def walk(node):
        nonlocal count
        if node == old:
            count += 1
            return new
        return [walk(x) for x in node] if isinstance(node, list) else node
    e.rows[va] = walk(e.rows[va])
    assert count, f'{va:x} has no {old}'


class Controls(unittest.TestCase):
    def refused(self, change, why):
        e = altered()
        change(e)
        with self.assertRaisesRegex(bf.Refused, why):
            bf.analyze(e)

    def test_reviewed_evidence(self):
        got = bf.analyze(base)
        self.assertEqual(got['grants'], [])
        self.assertEqual(len(got['sites']), 14)
        self.assertEqual(got['sites']['419ec4']['return_slot_offset'], 0x84)
        self.assertEqual(got['sites']['404371']['return_slot_offset'], 0xdc)

    def test_virtual_target_comes_from_the_constructed_object(self):
        self.refused(lambda e: write(e, 0x8a7e78, (0x41a010).to_bytes(4, 'little')), 'vtable entries')
        self.refused(lambda e: write(e, 0x8a7e98, (0x419df0).to_bytes(4, 'little')), 'vtable entries')
        self.refused(lambda e: swap(e, 0x419d68, ['const', 0x8a7e74, 4], ['const', 0x8a705c, 4]), 'reviewed vtable')
        self.refused(lambda e: swap(e, 0x403d8c, ['const', 0xc, 4], ['const', 8, 4]), 'filesystem at')
        self.refused(lambda e: swap(e, 0x404946, ['const', 0xa53f10, 4], ['const', 0xa53f14, 4]), 'singleton address')
        self.refused(lambda e: swap(e, 0x40435d, ['const', 4, 4], ['const', 0x10, 4]), '404371')
        self.refused(lambda e: swap(e, 0x404358, ['const', 0xc, 4], ['const', 8, 4]), '404371|unresolved')
        self.refused(lambda e: write(e, 0x8a7fb8, (0x41aa30).to_bytes(4, 'little')), 'deleting destructor')

    def test_request_arguments(self):
        self.refused(lambda e: swap(e, 0x404360, ['register', bf.EBP, 4], ['register', bf.EDI, 4]), '404371 request')
        self.refused(lambda e: write(e, 0x8a6c38, b'P'), '404371 name')
        self.refused(lambda e: write(e, 0x8a7744, b'w'), 'open mode')
        self.refused(lambda e: swap(e, 0x419eb1, ['const', 0, 4], ['const', 1, 4]), 'probe output buffer')
        self.refused(lambda e: swap(e, 0x419eac, ['const', 0x48, 4], ['const', 0x4c, 4]), 'probe output buffer|probe outcomes')
        self.refused(lambda e: swap(e, 0x41a0df, ['const', 2, 4], ['const', 1, 4]), 'seek arguments')
        self.refused(lambda e: swap(e, 0x41a233, ['const', 1, 4], ['const', 2, 4]), 'fread request')

    def test_handle_order_and_single_close(self):
        def close_as_tell(e):
            write(e, 0x41a27c, FTELL.to_bytes(4, 'little'))
            swap(e, 0x41a27a, ['ram', FCLOSE, 4], ['ram', FTELL, 4])
        self.refused(close_as_tell, 'file order')
        self.refused(lambda e: swap(e, 0x41a279, ['register', bf.EDI, 4], ['register', bf.ESI, 4]), 'file handle differs')
        self.refused(lambda e: swap(e, 0x41a0e3, ['register', bf.EDI, 4], ['register', bf.EBX, 4]), 'file handle differs')
        # Null test removed: a failed open would reach fseek.
        self.refused(lambda e: swap(e, 0x41a0cc, ['ram', 0x41a0d9, 4], ['ram', 0x41a0ce, 4]), 'FILE pointer|null handle')

    def test_block_ownership(self):
        self.refused(lambda e: swap(e, 0x41a16f, ['const', 1, 4], ['const', 2, 4]), 'reference|leaks|condition')
        self.refused(lambda e: write(e, 0x41a865, b'\1'), 'initial state')
        self.refused(lambda e: swap(e, 0x41a1a9, ['const', 0xffffffff, 4], ['const', 0, 4]), 'leaks its block')
        self.refused(lambda e: swap(e, 0x4043e1, ['const', 1, 4], ['const', 0, 4]), 'BinaryPtr copy')

    def test_abi_and_ownership_evidence(self):
        def ret4(e):
            for va in (0x419f57, 0x419f6e):
                write(e, va, bytes.fromhex('c20400'))
                swap(e, va, ['const', 8, 4], ['const', 4, 4])
        self.refused(ret4, 'return address|return slot|unbalanced|callee-saved|reviewed body|cleanup|call shape|4043ab request')
        self.refused(lambda e: write(e, 0x419f58, b'\x0c'), 'differs from its P-Code')
        self.refused(lambda e: e.slots.update({0x8a40d8: ('KERNEL32.dll', 'DeleteFileA')}), 'no contract')
        self.refused(lambda e: e.slots.update({FOPEN: ('MSVCR80.dll', 'freopen')}), 'no contract')
        self.refused(lambda e: e.rows.pop(0x419eb1), 'control leaves')
        self.refused(lambda e: e.ranges.update({0x419df0: [(0x419df0, 0x419ec0)]}), 'control leaves|cleanup')

    def test_sites_must_still_be_the_reviewed_stops(self):
        for va in (0x404371, 0x4043ab, 0x419ec4, 0x419c0e, 0x41a0e4, 0x41a27a):
            self.refused(lambda e: e.sites.update({va: (e.sites[va][0], 'service', '')}), 'not the reviewed stop')
            self.refused(lambda e: e.sites.update({va: (0x401000, *e.sites[va][1:])}), 'not the reviewed stop')
            self.refused(lambda e: e.sites.pop(va), 'not the reviewed stop')
        self.refused(lambda e: e.sites.update({0x419d20: (0x419d20, 'native', '')}), 'RDTSC')

    def test_every_call_byte_is_joined_with_its_ir(self):
        checked = 0
        for name in bf.analyze(base)['sites']:
            va = int(name, 16)
            row = base.rows[va]
            bf.join_call(base, row)
            for i in range(row[1]):
                for bit in range(8):
                    e = altered()
                    write(e, va + i, bytes([base.raw(va + i, 1)[0] ^ 1 << bit]))
                    with self.assertRaises(bf.Refused):
                        bf.join_call(e, row)
                    checked += 1
        self.assertEqual(checked, 8 * sum(base.rows[int(n, 16)][1] for n in bf.analyze(base)['sites']))


if __name__ == '__main__':
    unittest.main()
