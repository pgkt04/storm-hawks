"""Static evidence controls only. No import, call or instruction is simulated."""
from copy import deepcopy
from pathlib import Path
import sys
import unittest

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd()
sys.path[:0] = [str(HERE), str(HERE / 'tools/lift/whole'), str(ROOT / 'tools/lift/whole')]
import narrow_calls as calls
import verify as proof


class Controls(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.export = ROOT / 'runs/sho-script-owners-913311e/export'
        cls.pe = proof.pinned(ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe', calls.IMAGE)
        cls.names = proof.imports(cls.pe)
        cls.owner_bytes = proof.pinned(cls.export / 'functions.tsv', calls.FUNCTIONS)
        cls.layout = proof.Layout(cls.owner_bytes)
        cls.raw = (HERE / 'proposed.tsv').read_bytes()
        cls.first = (HERE / 'empty.tsv').read_bytes()
        cls.review = calls.collect(cls.export, cls.pe, cls.layout, cls.names, {}, cls.raw, proof.digest(cls.raw))

    def test_approval_is_not_structural_eligibility(self):
        self.assertEqual(proof.approve(self.first, proof.digest(self.first)), proof.HEADER)
        self.assertEqual(calls.collect(self.export, self.pe, self.layout, self.names, {}, self.first,
                                       proof.digest(self.first)), {})
        for raw in (self.raw, self.first+calls.VIEWS[0].line(), self.first+b'\n'):
            with self.subTest(ledger=raw), self.assertRaises(ValueError):
                proof.approve(raw, proof.digest(raw))
        with self.assertRaises(ValueError):
            proof.approve(self.first, proof.digest(self.raw))

    def test_manifest_closed_world(self):
        a, b, _ = (v.line() for v in calls.VIEWS)
        for raw in (self.first+a+a, self.first+b+a, self.first+a[:-1], self.first+b'\n',
                    self.raw.replace(b'\n', b'\r\n'), self.raw.replace(b'0xe0', b'0x0e0'),
                    self.raw.replace(b'0x581f89', b'0x404382'), self.raw.replace(b'0x581f9a', b'0x581f9b'),
                    self.raw.replace(b'narrow_view', b'other'), self.raw.replace(b'0x8a4354', b'0x8a4338')):
            with self.subTest(ledger=raw), self.assertRaises(ValueError):
                calls._selected(raw, proof.digest(raw))
        with self.assertRaises(ValueError):
            calls._selected(self.raw, proof.digest(self.first))

    def test_import_name_and_aliases(self):
        for changed in ({proof.SLOT: 'other.dll!'+proof.SYMBOL.split('!')[1]},
                        {0x111111: proof.SYMBOL}, {0x8a4470: 'other-overload'},
                        {0x8a4338: proof.SYMBOL}, {0x8a4334: 'other-constructor'}):
            with self.subTest(change=changed), self.assertRaises(ValueError):
                calls.collect(self.export, self.pe, self.layout, self.names | changed, {},
                              self.raw, proof.digest(self.raw))

    def test_checkpoint_in_corroborating_scope(self):
        for va in (proof.SINK, 0x581f89, 0x581f5b, 0x586330, 0x40f1dc):
            with self.subTest(address=va), self.assertRaises(ValueError):
                calls.collect(self.export, self.pe, self.layout, self.names, {va}, self.raw, proof.digest(self.raw))

    def test_narrowest_member_extent(self):
        # Invented secondary-save band ends at +20. State +60 means the
        # primary cookie begins at +48: exactly one eligible 28-byte extent.
        self.assertTrue(proof.extent(20, 60))
        for delta, state in ((16, 60), (20, 59), (21, 64), (24, 60), (-4, 60), (0x100000014, 60)):
            self.assertFalse(proof.extent(delta, state))

    def test_import_graph_exact_types_widths_and_stack(self):
        for view in calls.VIEWS:
            pc = view.pc
            node = [pc, 6, 'CALL', proof.import_call(pc, calls.SLOT)]
            def match(row, widths=b'\x08', owner=view.owner, approval=self.review):
                return calls.match(approval, row, owner, self.pe, self.layout, widths)
            self.assertEqual(match(node), 'narrow_view')
            self.assertIsNone(match(node, approval={}))
            self.assertIsNone(match(node, owner=view.owner+1))
            for width in (b'', b'\x04', b'\x08\x08'):
                self.assertIsNone(match(node, width))
            for wrong in ((view.owner, view.delta+4), (view.owner, float(view.delta)),
                          (view.owner, view.delta-4), [view.owner, view.delta]):
                self.assertIsNone(match(node, approval={pc: wrong}))
            for path, replacement in (
                    ((0,), float(pc)), ((1,), 6.0), ((1,), 5), ((2,), 'CALLIND'),
                    ((3, 0, 2, 0, 1), 0x8a4338), ((3, 0, 2, 0, 2), 8),
                    ((3, 1, 0), 'INT_ADD'), ((3, 1, 2, 1, 1), 8), ((3, 1, 1, 1), 12),
                    ((3, 2, 2, 0, 2), False), ((3, 2, 2, 2, 1), pc+5),
                    ((3, 2, 2, 1), ['register', 12, 4]), ((3, 3, 2, 0), ['register', 0, 4])):
                altered = deepcopy(node)
                ptr = altered
                for index in path[:-1]:
                    ptr = ptr[index]
                ptr[path[-1]] = replacement
                with self.subTest(pc=hex(pc), path=path, to=replacement):
                    self.assertIsNone(match(altered))

    def test_byte_frame_cannot_drift(self):
        # Mutate one position of inert evidence at a time; the only consumer is
        # a byte-pattern predicate. No file is patched and no code is executed.
        data = bytearray(self.pe[:0x186500])
        for view in calls.VIEWS:
            self.assertTrue(calls._frame(view, data))
            for addr in [calls.SINK, *range(view.lea, view.pc+20)]:
                pos = addr-calls.BASE
                data[pos] ^= 1
                self.assertFalse(calls._frame(view, data), hex(addr))
                data[pos] ^= 1

    def test_owner_and_sink_thunks(self):
        layout = proof.Layout(self.owner_bytes)
        for view in calls.VIEWS:
            row = [view.pc, 6, 'CALL', proof.import_call(view.pc, calls.SLOT)]
            for addr in (view.owner, calls.SINK):
                layout.thunks.add(addr)
                self.assertIsNone(calls.match(self.review, row, view.owner, self.pe, layout, b'\x08'))
                layout.thunks.remove(addr)

    def test_corridor_ingress_or_pointer(self):
        edges = {0x581f85: [0x581f74], 0x581f9d: [0x581f83], 0x586308: [0x5861b1],
                 0x586323: [0x586306], 0x586462: [0x586444], 0x58632a: [0x58645d, 0x586484]}
        for dest in (0x581f53, 0x581f89, 0x586315, 0x58631b, 0x58647a, 0x58632b):
            with self.subTest(destination=dest), self.assertRaises(ValueError):
                proof.contacts(self.pe, edges | {dest: [0x1000]})
        data = bytearray(self.pe)
        data[0x4c3000:0x4c3004] = (0x58631b).to_bytes(4, 'little')
        with self.assertRaises(ValueError):
            proof.contacts(data, edges)


if __name__ == '__main__':
    unittest.main(verbosity=2)
