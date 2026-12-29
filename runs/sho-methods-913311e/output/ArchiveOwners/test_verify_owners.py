"""Synthetic TSV field/interval controls only: python -I -B test_verify_owners.py."""
import hashlib
from io import BytesIO
from pathlib import Path
import sys
import unittest

# Under -I, import only our trusted sibling (never a file from an input path).
sys.path.append(str(Path(__file__).resolve().parent))
from verify_owners import FUNCTIONS, PROPOSED, SITES, Refused, verify


def table(header, *rows):
    return b'\n'.join((header, *rows, b''))


def func(entry, name, ranges, thunk=0):
    size = sum(hi - lo + 1 for lo, hi in ranges)
    bounds = ';'.join(f'{lo:08x}-{hi:08x}' for lo, hi in ranges)
    return f'{entry:08x}\t{name}\t{thunk}\tDEFAULT\t{size}\t{bounds}'.encode()


def site(va, size, owner=None, kind='native', reason=''):
    claim = '' if owner is None else hex(owner)
    # Opaque metadata: no guest opcodes, instruction bytes, P-Code or evaluation.
    return f'{va:#x}\t{size}\t0\t{claim}\tSYNTHETIC\t{kind}\t\t{reason}'.encode()


OLD_A = func(0x1010, 'a', [(0x1000, 0x1000), (0x1010, 0x1013)])
OLD_T = func(0x1040, 't', [(0x1040, 0x1041)], thunk=1)
A_RANGES = [(0x1003, 0x1004), (0x1014, 0x1018), (0x101a, 0x101b)]
ADD_A = func(0x1014, 'b', A_RANGES)
ADD_B = func(0x1020, 'c', [(0x1020, 0x1024)])
W_A = b'0x1014\t0x900c\t0x9000\t0x9014\t3\tmetadata-A'
W_B = b'0x1020\t0x9010\t0x9000\t0x9014\t3\tmetadata-B'
OLD = table(FUNCTIONS, OLD_A, OLD_T)
LEDGER = table(SITES, site(0x1000, 1, 0x1010), site(0x1003, 2),
               site(0x1010, 2, 0x1010), site(0x1012, 2, 0x1010),
               site(0x1014, 2), site(0x1016, 1), site(0x1017, 2),
               site(0x101a, 2, kind='stop', reason='offline:synthetic-denial'),
               site(0x101c, 1), site(0x1020, 3), site(0x1023, 2), site(0x1040, 2, 0x1040))
PROP = table(PROPOSED, W_A, W_B)
NEW = table(FUNCTIONS, OLD_A, ADD_A, OLD_T)


def run(*, old=OLD, sites=LEDGER, proposed=PROP, new=NEW, **overrides):
    # These pins are for synthetic parser tests, not a production CLI override.
    def digest(data):
        return hashlib.sha256(data).hexdigest()
    pins = dict(old_sha=digest(old), sites_sha=digest(sites), proposed_sha=digest(proposed))
    pins.update(overrides)
    return verify(BytesIO(old), BytesIO(sites), BytesIO(proposed), BytesIO(new), **pins)


class Ownership(unittest.TestCase):
    def test_vetted_subset_with_lower_island_hole_old_thunk_and_preserved_stop_obligation(self):
        result = run()
        self.assertEqual(result['added_entries'], ['0x1014'])
        self.assertEqual(result['skipped_entries'], ['0x1020'])
        self.assertEqual((result['added_body_bytes'], result['added_sites']), (9, 5))
        self.assertEqual(result['added_w10_stop_classes'], {'offline': 1})
        self.assertEqual(result['old_thunks'], 1)
        self.assertEqual(result['authorization'], 'none')
        exact_delta = (b'va\tsize\towner\n0x1003\t2\t0x1014\n0x1014\t2\t0x1014\n'
                       b'0x1016\t1\t0x1014\n0x1017\t2\t0x1014\n0x101a\t2\t0x1014\n')
        self.assertEqual(result['expected_owner_delta_sha256'], hashlib.sha256(exact_delta).hexdigest())

    def test_all_or_none_materialized(self):
        full = run(new=table(FUNCTIONS, OLD_A, ADD_A, ADD_B, OLD_T))
        self.assertEqual((full['added_body_bytes'], full['added_sites'], full['skipped_entries']), (14, 7, []))
        none = run(new=OLD)
        self.assertEqual((none['added_body_bytes'], none['skipped_entries']), (0, ['0x1014', '0x1020']))

    def test_changed_owners_and_invalid_extents(self):
        def changed(ranges):
            return table(FUNCTIONS, OLD_A, func(0x1014, 'b', ranges), OLD_T)
        cases = [
            ('removed old owner', 'missing or changed', {'new': table(FUNCTIONS, ADD_A, OLD_T)}),
            ('old range changed equal size', 'missing or changed', {'new': NEW.replace(b'00001000-00001000', b'00001001-00001001')}),
            ('old thunk cleared', 'missing or changed', {'new': NEW.replace(b't\t1\tDEFAULT', b't\t0\tDEFAULT')}),
            ('old reclassification', 'missing or changed', {'new': NEW.replace(b'a\t0\tDEFAULT', b'a\t0\tIMPORTED')}),
            ('added thunk', 'marked thunk', {'new': NEW.replace(b'b\t0\tDEFAULT', b'b\t1\tDEFAULT')}),
            ('missing proposal', 'absent from reviewed', {'proposed': table(PROPOSED, W_B)}),
            ('duplicate owner', 'duplicate entry', {'new': NEW + ADD_A + b'\n'}),
            ('wrong byte count', 'incorrect body byte count', {'new': NEW.replace(b'DEFAULT\t9\t', b'DEFAULT\t8\t')}),
            ('missing own entry', 'entry outside', {'new': changed([(0x1016, 0x1018)])}),
            ('old/new overlap', 'overlapping owner ranges', {'new': changed([(0x1013, 0x1018)])}),
            ('new/new overlap', 'overlapping owner ranges', {'new': NEW + func(0x1020, 'c', [(0x1017, 0x1018), (0x1020, 0x1024)]) + b'\n'}),
            ('internal overlap', 'overlapping or unsorted ranges', {'new': changed([(0x1014, 0x1017), (0x1017, 0x1018)])}),
            ('middle gap', 'gap or partial instruction', {'new': changed([(0x1014, 0x101b)])}),
            ('partial first instruction', 'gap or partial instruction', {'new': changed([(0x1004, 0x1004), (0x1014, 0x1018)])}),
            ('partial last instruction', 'gap or partial instruction', {'new': changed([(0x1014, 0x1017)])}),
            ('wholly unlisted island', 'unlisted byte', {'new': changed([(0x1008, 0x1009), (0x1014, 0x1018)])}),
            ('unlisted suffix at EOF', 'unlisted byte', {'new': changed([(0x1014, 0x1018), (0x1100, 0x1100)])}),
            ('W10 old owner changed', 'W10 owner disagrees', {'sites': LEDGER.replace(site(0x1012, 2, 0x1010), site(0x1012, 2))}),
            ('W10 added interior claim', 'already owns site', {'sites': LEDGER.replace(site(0x1016, 1), site(0x1016, 1, 0x1010))}),
            ('W10 spurious claim outside bodies', 'outside supplied old bodies', {'sites': LEDGER.replace(site(0x101c, 1), site(0x101c, 1, 0x1010))}),
            ('overlapping W10 rows', 'overlapping or unsorted instruction', {'sites': LEDGER.replace(site(0x101c, 1), site(0x101b, 2))}),
            ('candidate policy column', 'unexpected header', {'new': NEW.replace(FUNCTIONS, FUNCTIONS + b'\tallow_indirect')}),
        ]
        for label, error, kw in cases:
            with self.subTest(label=label), self.assertRaisesRegex(Refused, error):
                run(**kw)

    def test_witness_shape_and_binding(self):
        cases = [
            ('duplicate proposal', W_A + b'\n' + W_A, 'unsorted/duplicate'),
            ('unsorted', W_B + b'\n' + W_A, 'unsorted/duplicate'),
            ('reused cell', W_A + b'\n' + W_B.replace(b'0x9010\t', b'0x900c\t'), 'reused cell'),
            ('unaligned', W_A.replace(b'0x900c', b'0x900d'), 'alignment'),
            ('exclusive end', W_A.replace(b'0x900c', b'0x9014'), 'outside half-open'),
            ('too many known cells', W_A.replace(b'\t3\t', b'\t5\t'), 'cell counts'),
            ('too many claimed unknown cells', (W_A + b'\n' + W_B).replace(b'\t3\t', b'\t4\t'), 'cell counts'),
            ('disagreeing run knowledge', W_A + b'\n' + W_B.replace(b'\t3\t', b'\t2\t'), 'cell counts'),
            ('empty reason', W_A.split(b'metadata-A')[0], 'missing reason'),
            ('wrong VA spelling', W_A.replace(b'0x1014', b'4116'), 'malformed integer'),
            ('already owned even when skipped', W_A.replace(b'0x1014', b'0x1010'), 'not a W10 blank-owner'),
            ('unlisted skipped entry', W_A.replace(b'0x1014', b'0x1019'), 'not a listed instruction start'),
            ('interior skipped entry', W_A.replace(b'0x1014', b'0x1015'), 'not a listed instruction start'),
        ]
        for label, content, error in cases:
            with self.subTest(label=label), self.assertRaisesRegex(Refused, error):
                run(proposed=table(PROPOSED, content), new=OLD)
        for pin in ('old_sha', 'sites_sha', 'proposed_sha'):
            with self.subTest(pin=pin), self.assertRaisesRegex(Refused, 'SHA-256 mismatch'):
                run(**{pin: '0' * 64})
        # Semantic change to a skipped site's stop class cannot hide behind an
        # unchanged ownership layout (raw W10 bytes, not just VA/size, are pinned).
        altered = LEDGER.replace(b'offline:synthetic-denial', b'weakened')
        with self.assertRaisesRegex(Refused, 'sites: SHA-256 mismatch'):
            run(sites=altered, sites_sha=hashlib.sha256(LEDGER).hexdigest())
        with self.assertRaisesRegex(Refused, 'proposed: SHA-256 mismatch'):
            run(proposed=PROP.replace(b'metadata-B', b'self-authorized'), proposed_sha=hashlib.sha256(PROP).hexdigest())


if __name__ == '__main__':
    unittest.main()
