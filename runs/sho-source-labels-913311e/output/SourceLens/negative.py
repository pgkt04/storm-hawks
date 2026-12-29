"""Invented records only: source coordinates, ownership ranges and alias framing."""
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import check_locations as lens


class Coordinates(unittest.TestCase):
    def setUp(self):
        self.tmp = TemporaryDirectory(dir=HERE)
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.name = 'bands/00000000.cpp'
        self.file = self.root / self.name
        self.file.parent.mkdir()
        self.entries = {16: False, 21: True}
        self.spans = [(16, 19, 16), (20, 21, 16), (21, 22, 21)]
        self.gaps = [(19, 20)]
        self.bounds = (16, 24)
        self.targets = dict.fromkeys(range(15, 26), False)
        self.targets[25] = True
        self.sites = (b'va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason\n'
                      b'0x10\t2\t0\t0x10\t-\ta\t\t\n0x12\t1\t0\t0x10\t-\tb\t\t\n'
                      b'0x14\t1\t0\t0x10\t-\tc\t\t\n0x15\t1\t0\t0x15\t-\td\t\t\n'
                      b'0x16\t2\t0\t\t-\te\t\t\n')
        self.source = (b'// case 0x10: decoy\ncase 0x10:\n// guest 0x10 size=2 ops=0 kind=a\n'
                       b'case 0x12:\n// guest 0x12 size=1 ops=0 kind=b\n'
                       b'// another label\ncase 0x14:\n// guest 0x14 size=1 ops=0 kind=c\n'
                       b'case 0x15:\n// guest 0x15 size=1 ops=0 kind=d\n'
                       b'case 0x16:\n// guest 0x16 size=2 ops=0 kind=e\n')

    def derive(self, name=None, pin=None):
        name = name or self.name
        (self.root / name).write_bytes(self.source)
        cases = lens.sources(self.root, {name: pin or lens.digest(self.source)}, [name])
        hits, n, orphan = lens.join(self.sites, cases, self.gaps, self.bounds, self.spans, self.entries, self.targets)
        return [lens.classify(t, d, self.bounds, self.entries, hits.get(t)) for t, d in self.targets.items()], n, orphan

    def test_distinctions(self):
        self.assertEqual(self.derive(), ([
            ('outside', '', '', ''), ('entry', '0x10', self.name, '2'),
            ('interior', '0x10', '', ''), ('interior', '0x10', self.name, '4'),
            ('gap', '', '', ''), ('interior', '0x10', self.name, '7'),
            ('thunk', '0x15', self.name, '9'), ('unowned', '', self.name, '11'),
            ('unowned', '', '', ''), ('outside', '', '', ''), ('data', '', '', '')], 5, 1))

    def test_stale_cold_seal_and_resealed_structural_errors(self):
        old = self.source
        self.source = old.replace(b'decoy', b'Decoy')
        with self.assertRaisesRegex(ValueError, 'unsealed'):
            self.derive(pin=lens.digest(old))
        self.assertEqual(self.derive()[0][1][-1], '2')  # fresh digest; same structure
        with self.assertRaises(ValueError):
            self.derive('bands/00010000.cpp')
        for bad in [old.replace(b'\ncase 0x10:', b'\n// case 0x10:'), old.replace(b'guest 0x15', b'guest 0x14'),
                    old.replace(b'kind=d', b'kind=b'), old.replace(b'size=2', b'size=1'),
                    old.replace(b'ops=0', b'ops=1'), old + old, old[:old.index(b'case 0x16:')]]:
            self.source = bad
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                self.derive()

    def test_disagreements(self):
        old = self.sites
        for wrong in [old.replace(b'\t0x10\t-', b'\t0x15\t-'), old.replace(b'\t\t-', b'\t0x10\t-'),
                      old.replace(b'\t0x15\t-', b'\t\t-'), old + old]:
            self.sites = wrong
            with self.subTest(wrong=wrong), self.assertRaises(ValueError):
                self.derive()
        self.sites = old
        for wrong in [[], [(18, 20)], [(19, 21)], [(19, 20), (20, 21)]]:
            self.gaps = wrong
            with self.subTest(wrong=wrong), self.assertRaises(ValueError):
                self.derive()
        self.gaps = [(19, 20)]
        self.spans[0] = (16, 17, 16)
        with self.assertRaises(ValueError):
            self.derive()
        with self.assertRaises(ValueError):
            lens.classify(17, False, self.bounds, {17: False}, (16, 16, self.name, 2, 'a'))
        with self.assertRaises(ValueError):
            lens.classify(16, True, self.bounds, self.entries, None)

    def test_aggregate(self):
        a = ('exports', '2', 'Star', 'x', 'method', '0x10', '0x20')
        b = ('members', '3', 'Star', 'x', 'getter', '0x10', '0x40')
        encode = lambda v: ('\t'.join(v) + '\n').encode('ascii')
        raw = lens.LABEL_HEADER.encode('ascii') + encode(a) + encode(b)
        self.assertEqual(lens.target_map([a, b], raw)[:2], ({16: False}, {16: 2}))
        for bad in [raw.replace(encode(a), b''), raw + encode(b), raw.replace(b'0x20', b'0x40'),
                    raw.replace(b'0x10', b'0x11'), raw.replace(b'\n', b'\r\n'), raw.replace(b'\t2\t', b'\t02\t'),
                    raw.replace(encode(a) + encode(b), encode(b) + encode(a)), raw[:-1]]:
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                lens.target_map([a, b], bad)
        with self.assertRaises(ValueError):
            lens.target_map([a[:4] + ('type',) + a[5:], b], None)


if __name__ == '__main__':
    unittest.main(verbosity=2)
