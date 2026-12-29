"""Static, data-only negative controls for module_flow. No guest code is run."""
from copy import deepcopy
import csv
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import audit_module_flow as audit
import emit as integer
import generate
import module_flow as flow


class ModuleFlow(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = audit.IMAGE.read_bytes()
        cls.use = flow.USES[0]
        cls.imports = generate.import_names(cls.image)
        with (audit.EXPORT / 'functions.tsv').open(encoding='utf-8') as src:
            cls.layout = generate.Layout(csv.DictReader(src, delimiter='\t'))
        cls.denied = generate.security_stops(audit.ROOT / 'tools/offline/checkpoints.tsv')
        cls.checked = flow.collect(audit.EXPORT, cls.image, cls.layout, cls.imports, cls.denied)
        sites = set(audit.FLOW) | {cls.use.resume}
        cls.calls = {pc: json.loads(line) for pc, line in integer.listing(
            audit.EXPORT / 'indexed', {p & ~0xffff for p in sites}) if pc in sites}
        _, cls.body = next(integer.gather(audit.EXPORT / 'indexed', {cls.use.owner: [(cls.use.owner, cls.use.end)]}))

    def test_identical_direct_api_different_consumers(self):
        # Both rows really are the same WINAPI stdcall import with a nullptr
        # argument and MAX_PATH capacity; only the first has the reviewed use.
        for pc, eligible in ((0x40349a, True), (0x7a0eef, False)):
            with self.subTest(pc=hex(pc)):
                row = self.calls[pc]
                self.assertTrue(flow._call(self.image, row, self.use.slot))
                self.assertEqual(flow.match(self.checked, row, self.layout.owner(pc), self.image), eligible)

    def test_denied_families_and_noncall(self):
        for pc in (0x749eab, 0x749ecb, 0x749ee2, 0x74f42e, 0x79eaa1, 0x79eb52):
            with self.subTest(pc=hex(pc)):
                self.assertFalse(flow.match(self.checked, self.calls[pc], self.layout.owner(pc), self.image))
        # In the real image this sequence is IN A GAP and has no recovered row.
        # Supplying even plausible invented IR at those actual raw bytes cannot be sufficient.
        for pc, slot in ((0x783104, 0x8a4104), (0x79e621, 0x8a4188), (0x7a210e, 0x8a4138)):
            with self.subTest(raw_pc=hex(pc)):
                row = deepcopy(self.calls[self.use.call])
                row[0] = pc
                row[3][0][2][0][1] = slot
                row[3][2][2][-1][1] = pc + 6
                self.assertTrue(flow._call(self.image, row, slot))
                self.assertFalse(flow.match(self.checked, row, self.layout.owner(pc), self.image))

    def test_both_import_slots_must_be_typed(self):
        # Same text at an unrelated IAT, forwarded spelling, or wrong C++ overload.
        for remove, substitute in ((self.use.slot, 'USER32.dll!GetModuleFileNameA'),
                                   (self.use.slot, 'KERNEL32.dll!GetModuleHandleA'),
                                   (self.use.ctor, 'MSVCP80.dll!basic_string')):
            with self.subTest(slot=hex(remove), substitute=substitute):
                changed = self.imports | {0x8a4190: self.imports[remove], remove: substitute}
                receipt = flow.collect(audit.EXPORT, self.image, self.layout, changed, self.denied)
                self.assertFalse(flow.match(receipt, self.calls[self.use.call], self.use.owner, self.image))

    def test_no_label_pc_or_stale_receipt(self):
        row = self.calls[self.use.call]
        for forged in (flow.FILENAME, frozenset({self.use.call}), {'slot': self.use.slot}):
            self.assertFalse(flow.match(forged, row, self.use.owner, self.image))
        self.assertFalse(flow.match(self.checked, row, 0x403570, self.image))
        # Change only the *later consumer's* buffer LEA; unchanged direct call
        # bytes/IR in a different image must not inherit the earlier receipt.
        image = bytearray(self.image)
        image[self.use.resume-integer.BASE+3] += 4
        image = bytes(image)
        self.assertTrue(flow._call(image, row, self.use.slot))
        self.assertFalse(flow.match(self.checked, row, self.use.owner, image))
        self.assertFalse(flow.collect(audit.EXPORT, image, self.layout, self.imports, self.denied).pcs)

    def test_unchanged_local_use_changed_downstream_helper(self):
        image = bytearray(self.image)
        image[0x403200-integer.BASE] ^= 1
        image = bytes(image)
        self.assertTrue(flow._proof(self.use, image, self.body))
        self.assertFalse(flow.collect(audit.EXPORT, image, self.layout, self.imports, self.denied).pcs)
    def test_offline_gate_at_operand_or_consumer(self):
        for denied in (self.use.call+2, self.use.resume, self.use.consume):
            with self.subTest(denied=hex(denied)):
                result = flow.collect(audit.EXPORT, self.image, self.layout, self.imports,
                                      self.denied | {denied: 'offline:blocked'})
                self.assertFalse(flow.match(result, self.calls[self.use.call], self.use.owner, self.image))

    def test_owner_boundaries(self):
        original = self.layout.rows[self.use.owner]
        def fragment(lo, hi):
            return dict(original, entry_va=f'{lo:08x}', inclusive_ranges=f'{lo:08x}-{hi-1:08x}',
                        body_byte_count=str(hi-lo))
        for layout in (generate.Layout([dict(original, thunk='1')]),
                       generate.Layout([fragment(self.use.owner, self.use.resume),
                                        fragment(self.use.resume, self.use.end)])):
            receipt = flow.collect(audit.EXPORT, self.image, layout, self.imports, self.denied)
            self.assertFalse(flow.match(receipt, self.calls[self.use.call], self.use.owner, self.image))

    def test_return_and_transfer_ir(self):
        for change in ('truncated instruction', 'different saved continuation', 'return store width',
                       'other IAT', 'register target', 'unrelated call temporary', 'extra effect', 'jump'):
            with self.subTest(change=change):
                row = deepcopy(self.calls[self.use.call]); ops = row[3]
                if change == 'truncated instruction': row[1] -= 1
                if change == 'different saved continuation': ops[2][2][2][1] += 1
                if change == 'return store width': ops[2][2][2][2] = 2
                if change == 'other IAT': ops[0][2][0][1] -= 4
                if change == 'register target': ops[0][2][0] = ['register', 24, 4]
                if change == 'unrelated call temporary': ops[-1][2][0][1] += 4
                if change == 'extra effect': ops.insert(0, ['COPY', ['register', 24, 4], [['const', 1, 4]]])
                if change == 'jump': row[2] = 'JMP'; ops[-1][0] = 'BRANCHIND'
                self.assertFalse(flow.match(self.checked, row, self.use.owner, self.image))

    def test_argument_and_consumer_provenance(self):
        # Exercise the semantic rule separately from the whole-owner fingerprint:
        # all of these alter data flow *without changing the path CALL itself*.
        for name, pc, value in (
                ('non-null module', 0x40348e, ['register', 28, 4]),
                ('push volatile unknown as module', 0x40348e, ['register', 8, 4]),
                ('wrong capacity', 0x40347f, ['const', 259, 4]),
                ('wrong stack destination', 0x403484, ['const', 100, 4]),
                ('different buffer at continuation', 0x4034a0, ['const', 96, 4]),
                ('consume return DWORD instead of path', 0x4034a4, ['register', 0, 4]),
                ('ctor object aliases path', 0x4034a5, ['const', 104, 4])):
            with self.subTest(name=name):
                rows = deepcopy(self.body)
                ins = next(row for row in rows if row[0] == pc)
                ins[3][0][2][0] = value
                try:
                    admitted = flow._stack_use(self.use, rows, self.image)
                except flow._NoProof:
                    admitted = False
                self.assertFalse(admitted)
                self.assertFalse(flow._proof(self.use, self.image, rows))


if __name__ == '__main__':
    unittest.main(verbosity=2)
