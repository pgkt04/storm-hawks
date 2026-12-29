"""In-memory negative controls: change one fact after loading the authenticated windows."""
from copy import deepcopy
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import runtime_proof as rp


class Refusals(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        repo = Path.cwd()
        cls.rows, _ = rp.scoped(repo / 'runs/sho-bringup-913311e/export')
        cls.bindings = rp.bindings(repo)
        cls.pages = json.loads(rp.checked(repo / 'runs/sho-whole-913311e/generated/image_data.json', rp.PAGES))
        slots = rp.transfers(cls.rows, cls.bindings)
        cls.layout = rp.check_windows(cls.rows, slots, cls.pages)

    def refuse(self, rows, bindings, pages, reason):
        with self.assertRaisesRegex(ValueError, reason):
            rp.check_windows(rows, rp.transfers(rows, bindings), pages)

    def test_missing_edge_and_missing_binding(self):
        rows = self.rows.copy()
        del rows[0x694cf0]
        self.refuse(rows, self.bindings, self.pages, 'missing or extra call')
        bindings = self.bindings.copy()
        del bindings[0x8a4060]
        self.refuse(self.rows, bindings, self.pages, 'service 0x694d01')

    def test_bad_stack_and_thread_operands(self):
        for pc, path, wrong, reason in (
                (0x694d01, (2, 2, 2, 1), 0x694d06, 'service 0x694d01'),  # wrong saved resume
                (0x694d27, (1, 2, 1, 1), 8, 'service 0x694d27'),        # wrong implicit push size
                (0x6955c0, (0, 2, 1, 1), 20, 'plain dword RET'),        # RET through EBP
                (0x6955a7, (0, 2, 1, 1), 0xfffffffc, 'return copy'),
                (0x694d15, (0, 2, 1, 1), 0x2c, 'thread dependency'),    # TLS rather than Self
                (0x694d1b, (0, 2, 0, 1), 4, 'thread dependency'),       # broken GPR dependency
                (0x694cfd, (0, 2, 1, 1), 0xffffffe8, 'output address')):
            with self.subTest(pc=hex(pc)):
                row = deepcopy(self.rows[pc])
                target = row[3]
                for key in path[:-1]:
                    target = target[key]
                target[path[-1]] = wrong
                self.refuse(self.rows | {pc: row}, self.bindings, self.pages, reason)

    def test_generated_tls_needs_a_distinct_grant(self):
        fields = ['0x401735', '7', '3', '0x401730', 'MOV', 'native', '', '']
        with self.assertRaisesRegex(ValueError, 'generated site disagrees'):
            rp.check_site(self.rows[0x401735], 0x401730, fields)

    def test_lock_page_not_writable(self):
        pages = deepcopy(self.pages)
        next(s for s in pages['sections'] if s['name'] == '.data')['rights'] = 'read'
        self.refuse(self.rows, self.bindings, pages, 'lock not in zero-filled RW data')

    def test_startup_output_clear_of_saved_words(self):
        startup = next(s for s in self.layout['services'] if s['service'] == 'startup_info')
        lo, hi = map(lambda n: int(n, 16), startup['output'])
        self.assertEqual(hi - lo, 68)
        self.assertGreaterEqual(lo, int(startup['after'], 16) + 16)  # saved cookie and three registers
        self.assertLessEqual(hi, 0x200000 - 28)  # saved stack pointer, followed by chain/handler/frame


if __name__ == '__main__':
    unittest.main()
