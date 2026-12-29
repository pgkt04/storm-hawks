"""Producer-vs-census validation and nonexecuting adversarial controls; run from checkout."""
from pathlib import Path
import sys
from types import SimpleNamespace
import unittest

HERE = Path(__file__).resolve().parent
ROOT = Path.cwd()
sys.path[:0] = [str(HERE), str(HERE / 'tests'), str(HERE / 'tools/lift/whole'), str(ROOT / 'tools/lift/whole')]
import check_limits as verify
import limits_calls as producer
import test_limits_calls


class Certificate(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.export = ROOT / verify.W22
        cls.image = bytearray(verify.pinned(ROOT / 'Storm Hawks Sky Race/dev/game/sho.exe', verify.CLIENT))
        cls.candidates = verify.census(ROOT)
        cls.raw = verify.HEADER + b''.join(cls.candidates.values())
        cls.providers = {0x8a4284: 'MSVCP80.dll!?max@?$numeric_limits@M@std@@SAMXZ',
                         0x8a42c8: 'MSVCP80.dll!?epsilon@?$numeric_limits@M@std@@SAMXZ'}
        cls.mapping = verify.owners((cls.export / 'functions.tsv').read_bytes(),
                                    (ROOT / 'tools/offline/checkpoints.tsv').read_bytes())
        for owner in set(cls.mapping.values()):
            cls.mapping[owner] = owner

    def collect(self, *, deny=(), imports=None, thunks=(), gap=None):
        layout = SimpleNamespace(owner=lambda pc: 0 if pc == gap else self.mapping.get(pc, 0), thunks=thunks)
        return producer.collect(self.export, self.image, layout, self.providers if imports is None else imports, deny)

    def test_scoped_certificate(self):
        sites = self.collect()
        self.assertEqual(sites.keys(), self.candidates.keys())
        self.assertEqual(self.raw, (HERE / 'proposed.tsv').read_bytes())
        layout = SimpleNamespace(owner=self.mapping.get, thunks=set())
        for pc, (owner, slot) in sites.items():
            row = test_limits_calls.instruction(pc, slot)
            effect = producer.match(sites, row, owner, self.image, layout, b'\x08')
            self.assertEqual(self.candidates[pc], f'{pc:#x}\t{owner:#x}\t{pc+6:#x}\t\t{slot:#x}\t{effect}\n'.encode())

    def test_control_role_and_owner_refusals(self):
        for changed in ({'deny': {0x598b7e}}, {'deny': {0x81fe60}}, {'gap': 0x824b81}, {'gap': 0x898cc9},
                        {'thunks': {0x898cb0}}, {'imports': {}},
                        {'imports': {**self.providers, 0x8a4284: self.providers[0x8a42c8]}}):
            with self.subTest(changed=changed), self.assertRaises(ValueError):
                self.collect(**changed)

    def test_raw_and_provider_refusals(self):
        # Mutate only a private byte buffer. No client or guest operation runs.
        for off in (0x60ab80, 0x6070cc, 0x607110, 0x4a4284, 0x4a42c8, 0x60a608, 0x60c258,
                    0x198b77, 0x198b8b, 0x19ebc3, 0x420594, 0x424b81, 0x498cc3, 0x498cc9, 0x4a6288):
            self.image[off] ^= 1
            try:
                with self.subTest(off=hex(off)), self.assertRaises(ValueError):
                    verify.providers(self.image)
                if off < 0x4a4000:
                    with self.subTest(window=hex(off)), self.assertRaises(ValueError):
                        self.collect()
            finally:
                self.image[off] ^= 1

    def test_selection_does_not_escalate(self):
        header = verify.HEADER
        one, two = self.candidates[0x898cb1], self.candidates[0x898cba]
        other = b'0x4312f0\t0x4312c0\t0x4312f5\t0x69521e\t0x8a45f8\tfloor_value\n'
        self.assertEqual(verify.select(self.candidates, header + other + one), {0x898cb1: one})
        self.assertEqual(verify.select(self.candidates, header + other), {})
        for bad in (one + one, two + one, one.rstrip(), one.replace(b'\n', b'\r\n'),
                    one.replace(b'0x898cb0', b'0x598680'), one.replace(b'0x898cb1', b'0x898cb2'),
                    one.replace(b'0x898cb7', b'0x898cb6'), one.replace(b'\t\t', b'\t0x69521e\t'),
                    one.replace(b'0x8a4284', b'0x8a42c8'), one.replace(b'max', b'epsilon'),
                    one.replace(b'0x898cb1', b'0x0898cb1'),
                    b'0x820590\t0x81fe60\t0x820596\t\t0x8a45ac\tceil_value\n'):
            with self.subTest(row=bad), self.assertRaises(ValueError):
                verify.select(self.candidates, header + bad)


if __name__ == '__main__':
    suite = unittest.TestSuite(unittest.defaultTestLoader.loadTestsFromTestCase(cls)
                               for cls in (test_limits_calls.LimitsCalls, Certificate))
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    raise SystemExit(not result.wasSuccessful())
