"""Synthetic registration aliases and sealed source evidence; no client execution."""
import io
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
import bindings


class BindingLookup(unittest.TestCase):
    labels = [dict(source='exports', line='2', role='type', scope='M', name='Ship', target='0x998000'),
              dict(source='exports', line='2', role='tp_new', scope='M', name='Ship', target='0x402010'),
              dict(source='slots', line='2', role='slot', scope='Ship', name='tp_new', target='0x402010')]
    refs = [dict(export_line='2', qualified_scope='spawn', name='M.Ship', spelling='Vehicle'),
            dict(export_line='2', qualified_scope='edit', name='M.Ship', spelling='M.Ship'),
            dict(export_line='', qualified_scope='spawn', name='M.Shpi', spelling='M.Shpi')]

    def test_same_address_does_not_merge_roles_or_invent_calls(self):
        rows, uses = bindings.select(self.labels, self.refs, address=0x402010)
        self.assertEqual([r['role'] for r in rows], ['tp_new', 'slot'])
        self.assertEqual([u['spelling'] for u in uses], ['Vehicle', 'M.Ship'])
        rows, uses = bindings.select(self.labels, self.refs, name='Ship.tp_new')
        self.assertEqual([r['role'] for r in rows], ['slot'])
        self.assertFalse(uses)
        with self.assertRaisesRegex(ValueError, 'no exact'):
            bindings.select(self.labels, self.refs, address=0x402011)

    def test_scope_retains_unresolved_use_and_alias(self):
        rows, uses = bindings.select(self.labels, self.refs, scope='spawn')
        self.assertEqual([r['role'] for r in rows], ['type', 'tp_new'])
        self.assertEqual([u['spelling'] for u in uses], ['Vehicle', 'M.Shpi'])
        rows, uses = bindings.select(self.labels, self.refs, name='M.Shpi')
        self.assertFalse(rows)
        self.assertEqual(uses, self.refs[-1:])

    def test_nonminimum_entry_unowned_and_gap_have_different_links(self):
        data = {'functions.tsv': (b'entry_va\tthunk\tinclusive_ranges\n'
                                  b'00402010\t0\t00402000-00402001;00402010-00402010\n'),
                'gaps.tsv': b'start\tend_exclusive\n0x402002\t0x402010\n'}
        band = b'// preamble\r\n'
        for pc in ('0x402000', '0x402010', '0x402011'):
            band += (f'case {pc}:\r\n// guest {pc} size=1 ops=1 kind=native\r\nop_test(m,{pc});\r\n').encode()
        data['bands/00400000.cpp'] = band
        labels = self.labels + [dict(role='getter', target=hex(pc)) for pc in (0x402011, 0x402002, 0x402000)]
        targets = bindings.locate(labels, data.__getitem__)
        sink = io.StringIO()
        bindings.locations(targets, sink)
        self.assertEqual(sink.getvalue().splitlines()[1:], [
            '0x402000\tinterior\t0x402010\tbands/00400000.cpp\t2', '0x402002\tgap\t\t\t',
            '0x402010\tentry\t0x402010\tbands/00400000.cpp\t5',
            '0x402011\tunowned\t\tbands/00400000.cpp\t8', '0x998000\tdata\t\t\t'])
        with self.assertRaisesRegex(ValueError, 'missing exact'):
            bindings.locate([dict(role='getter', target='0x402001')], data.__getitem__)
        with self.assertRaisesRegex(ValueError, 'type record'):
            bindings.locate([dict(role='type', target='0x402010')], data.__getitem__)

    def test_changed_snapshot_is_not_used(self):
        with TemporaryDirectory() as tmp:
            (Path(tmp) / 'INDEX.json').write_bytes(b'{}')
            with self.assertRaisesRegex(ValueError, 'SHA-256 mismatch'):
                bindings.snapshot(Path(tmp), '0' * 64)


if __name__ == '__main__':
    unittest.main()
