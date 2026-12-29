"""For Main: synthetic TSV, ownership and byte-interval failures only."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import claims


E = 0x1010
ALLOWED = {E: (E, 0x2000, 0x2005, 0x2010, E+10, claims.TAIL),
           0x1020: (0x1020, 0x2100, 0x2105, 0x210a, 0x102b, claims.RET)}
HEADER = claims.HEADER+'\n'
FIRST = '0x1010\t0x2000\t0x2005\t0x2010\t0x101a\tregistered_direct_tail\n'
SECOND = '0x1020\t0x2100\t0x2105\t0x210a\t0x102b\tregistered_plain_return\n'
DECL = claims.FUNCTIONS+'\n'
OLD = '00001000\tFUN_00001000\t0\tDEFAULT\t1\t00001000-00001000\n'
NEW = '00001010\tFUN_00001010\t0\tDEFAULT\t10\t00001010-00001019\n'


class ClaimFailures(unittest.TestCase):
    def test_proposal(self):
        refused = {0x1030: 'route_service'}
        for text, error in (
            (HEADER+FIRST, 'omitted'),
            (HEADER+FIRST+FIRST+SECOND, 'duplicate'),
            (HEADER+SECOND+FIRST, 'out of order'),
            (HEADER+FIRST+SECOND.rstrip(), 'terminal newline'),
            (HEADER+FIRST+SECOND.replace('0x1020', '0x1030'), 'route_service'),
            (HEADER+FIRST+SECOND.replace('0x1020', '0x1021'), 'not an orphan'),
            (HEADER+FIRST.replace('0x1010', '0x01010')+SECOND, 'noncanonical'),
            (HEADER+FIRST.replace('0x2005', '0x200b')+SECOND, 'unproved push'),
            (HEADER+FIRST.replace('0x2000', '0x2100')+SECOND, 'unproved root'),
            (HEADER+FIRST.replace('0x2010', '0x200a')+SECOND, 'unproved registration_call'),
            (HEADER+FIRST.replace('0x101a', '0x1019')+SECOND, 'unproved end_exclusive'),
            (HEADER+FIRST.replace('0x101a', '0x101b')+SECOND, 'unproved end_exclusive'),
            (HEADER+FIRST.replace(claims.TAIL, claims.RET)+SECOND, 'unproved reason'),
            (HEADER+FIRST.replace(claims.TAIL, 'plain-ret')+SECOND, 'malformed proposal'),
        ):
            with self.subTest(text=text), self.assertRaisesRegex(claims.Refusal, error):
                claims.proposal(text.encode(), ALLOWED, refused)

    def test_owner_subset(self):
        old, _ = claims.owners((DECL+OLD).encode())
        result = claims.additions((DECL+OLD+NEW).encode(), old, ALLOWED)
        self.assertEqual(result['added'], ['0x1010'])
        self.assertEqual(result['skipped'], ['0x1020'])
        for text, error in (
            (NEW, 'missing prior'),
            (OLD.replace('DEFAULT', 'ANALYSIS')+NEW, 'changed'),
            (OLD+NEW+NEW, 'duplicate'),
            (OLD+NEW.replace('0000101', '0000103'), 'unproposed'),
            (OLD+NEW.replace('FUN_00001010', 'FUN_00001000'), 'alias'),
            (OLD+NEW.replace('\t0\t', '\t1\t'), 'thunk'),
            (OLD+NEW.replace('10\t00001010-', '11\t00001010-'), 'byte count'),
            (OLD+NEW.replace('10\t00001010-00001019', '11\t00001010-0000101a'), 'inexact extent'),
            (OLD+NEW.replace('10\t00001010-00001019', '9\t00001010-00001018'), 'inexact extent'),
            (OLD+NEW.replace('00001010-00001019', '00001010-00001014;00001016-0000101a'), 'inexact extent'),
            (OLD+NEW.replace('10\t00001010-', '11\t00001000-00001000;00001010-'), 'overlap'),
        ):
            with self.subTest(text=text), self.assertRaisesRegex(claims.Refusal, error):
                claims.additions((DECL+text).encode(), old, ALLOWED)

    def test_boundary_failures(self):
        # Only site labels, ownership and padding. No decoder or operation model.
        image = claims.Image.__new__(claims.Image)
        image.sections = {'.text': (0x1000, 32, 32, 0)}
        image.data = b'\0'+b'\xcc'*15+bytes(10)+b'\xcc'*6
        sites = {0x1000: (1, 0, 'RET', 0x1000), E: (5, 0, 'MOV', None),
                 E+5: (5, 0, 'JMP', None), 0x1020: (1, 0, 'RET', 0x1020)}
        self.assertEqual(claims.envelope(E, sorted(sites), sites, image), E+10)
        for key, value, error in (
            (0x1000, (1, 0, 'MOV', 0x1000), 'fallthrough'),
            (E, (5, 0, 'MOV', E), 'owned byte'),
            (E+5, (5, 0, 'JMP', 0x1000), 'owned byte'),
            (E, (4, 0, 'MOV', None), 'open boundary'),
            (E+5, (4, 0, 'JMP', None), 'padding'),
            (E+5, (5, 0, 'MOV', None), 'continuation'),
        ):
            changed = {**sites, key: value}
            with self.subTest(value=value), self.assertRaisesRegex(claims.Refusal, error):
                claims.envelope(E, sorted(changed), changed, image)


if __name__ == '__main__':
    unittest.main()
