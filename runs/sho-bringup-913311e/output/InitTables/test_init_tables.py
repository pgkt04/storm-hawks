"""Synthetic static-join controls, no client inputs. TMPDIR/TEMP may select a scratch directory."""
from dataclasses import replace
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import init_tables as t


class Tables(unittest.TestCase):
    def test_half_open_order_nulls_and_duplicate_targets(self):
        base = 0x1000
        spec = replace(t.CPP, begin=base + 4, end=base + 20)
        x, y = 0x402000, 0x401300
        raw = struct.pack('<6I', 17, x, 0, y, x, 42)
        reference = dict(zip(spec.slots(), (x, 0, y, x), strict=True))
        cells = list(t.slot_order(spec, {base: raw}, reference, 'ref'))
        self.assertEqual([c[1:] for c in cells], [(base+4, x, 'ref'), (base+8, 0, 'ref'),
                                                   (base+12, y, 'ref'), (base+16, x, 'ref')])
        # Same multiset of non-null addresses does not prove slot order.
        reference[base+4], reference[base+12] = reference[base+12], reference[base+4]
        with self.assertRaisesRegex(ValueError, 'slot 0x1004'):
            list(t.slot_order(spec, {base: raw}, reference, 'ref'))

    def test_missing_order_witness_never_substitutes_word_or_null(self):
        spec = replace(t.C, begin=0x1000, end=0x1008)
        data = {spec.begin: struct.pack('<2I', 0, 0x401100)}
        self.assertEqual([r[2:] for r in t.slot_order(spec, data, {}, 'ref')],
                         [(0, 'unknown'), (0x401100, 'unknown')])
        self.assertEqual([r[2:] for r in t.slot_order(spec, {}, {0x1000: 0, 0x1004: 0x401100}, 'ref')],
                         [(None, 'unknown'), (None, 'unknown')])

    def test_literal_prefix_only_zero_extends_after_matching_mapping(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'pages.cpp'
            path.write_bytes(b'constexpr pcode::u8 page_1000[] =\n "\\x01";\n'
                             b'constexpr Page records[] = {\n    {0x1000, Rights::read, prefix(page_1000)},\n'
                             b'    {0x2000, Rights::read, {}},\n};\n')
            pages = t.page_prefixes(path, {0x1000, 0x2000, 0x3000})
            self.assertEqual([t.word_at(pages, pc) for pc in (0x1000, 0x1004, 0x2000, 0x3000)], [1, 0, 0, None])
            path.write_bytes(path.read_bytes().replace(b'prefix(page_1000)', b'prefix(page_2000)'))
            with self.assertRaisesRegex(ValueError, 'unexpected mapping at 0x1000'):
                t.page_prefixes(path, {0x1000})

    def test_reference_cannot_silently_sort_or_duplicate_slots(self):
        spec = replace(t.CPP, begin=0x1000, end=0x1010)
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'ref.tsv'
            for bad in (0x1000, 0x1004, 0x1010, 0x1006):
                with self.subTest(bad=bad):
                    path.write_text(f'slot_va\ttarget_va\n1004\t401000\n{bad:x}\t401100\n', encoding='ascii')
                    with self.assertRaisesRegex(ValueError, 'reference slot'):
                        t.reference(path, spec)

    def test_discontiguous_body_does_not_own_hole(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'functions.tsv'
            path.write_text('entry_va\tinclusive_ranges\tthunk\tname\n'
                            '00401000\t00401000-00401001;00401010-00401012\t0\tf\n', encoding='ascii')
            owners = t.owners(path, {0x401000, 0x40100f, 0x401010, 0x401012, 0x401013})
            self.assertEqual(set(owners), {0x401000, 0x401010, 0x401012})

    def test_instruction_or_pseudoc_header_is_not_entry_coverage(self):
        pc = 0x401000
        site = {'owner': '', 'mnemonic': 'PUSH', 'size': '1', 'ops': '1', 'kind': 'native', 'reason': ''}
        w1 = {pc: 'seeded-pseudoc'}
        head = {pc: [pc, 1, 'PUSH', [['COPY', None, []]]]}
        self.assertEqual(t.coverage(pc, w1, {}, {}, head, {pc: site}),
                         ('seeded-pseudoc', 'unknown', 'PUSH', 'orphan', 'native', '-', 'unknown'))
        site['owner'] = hex(pc)  # A site owner without a matching W4 function row is not an entry proof.
        self.assertEqual(t.coverage(pc, w1, {}, {}, head, {pc: site})[3], 'unknown')
        self.assertEqual(t.coverage(pc, w1, {}, {}, {}, {})[2:], ('unknown',)*5)

    def test_wrong_thunk_binding_missing_pop_and_changed_checkpoint_are_refused(self):
        # A small synthetic evidence slice, not a callback or program.
        s = replace(t.CPP, call=0x401020, thunk=0x401040, iat=0x402000, begin=0x403000, end=0x403010)
        esp, tmp, ramspace = ['register', 16, 4], ['unique', 32, 4], ['space', 'ram', 0]
        def c(x): return ['const', x, 4]
        def mem(x): return ['ram', x, 4]
        sub = ['INT_SUB', esp, [esp, c(4)]]
        pop = [['COPY', tmp, [c(0)]], ['LOAD', tmp, [ramspace, esp]], ['INT_ADD', esp, [esp, c(4)]],
               ['COPY', ['register', 4, 4], [tmp]]]
        h = {pc: [pc, 1, 'POP', pop] for pc in [s.call + 5, s.call + 6]}
        for pc, arg in ((s.call - 10, s.end), (s.call - 5, s.begin)):
            h[pc] = [pc, 5, 'PUSH', [['COPY', tmp, [c(arg)]], sub, ['STORE', None, [ramspace, esp, tmp]]]]
        h[s.call] = [s.call, 5, 'CALL', [sub, ['STORE', None, [ramspace, esp, c(s.call + 5)]], ['CALL', None, [mem(s.thunk)]]]]
        h[s.thunk] = [s.thunk, 6, 'JMP', [['BRANCHIND', None, [mem(s.iat)]]]]
        db = {pc: {'entry_va': hex(t.OWNER)} for pc in h}
        db[s.thunk] = {'entry_va': hex(s.thunk), 'thunk': '1'}
        imp = {s.iat: [(t.MODULE, t.C.symbol)]}  # Looks similar but has the wrong callback return ABI.
        sites = {s.call: {'mnemonic': 'CALL', 'kind': 'call', 'reason': '', 'owner': hex(t.OWNER), 'target': hex(s.thunk)},
                 s.thunk: {'mnemonic': 'JMP', 'kind': 'stop', 'reason': 'indirect-or-local-branch', 'owner': hex(s.thunk)}}
        with self.assertRaisesRegex(ValueError, 'sho.exe import'):
            t.verify_anchor(s, h, db, sites, imp)
        imp[s.iat] = [(t.MODULE, t.CPP.symbol)]
        with self.assertRaisesRegex(ValueError, 'changed W4 stop'):
            t.verify_anchor(s, h, db, sites, imp)
        del h[s.call + 6]
        with self.assertRaisesRegex(ValueError, 'W3 POP'):
            t.verify_anchor(s, h, db, sites, imp)

    def test_sparse_queries_at_and_between_rows(self):
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / 'sites.tsv'
            with path.open('w', encoding='ascii') as dst:
                dst.write('\t'.join(t.SITES_HEADER) + '\n')
                for i in range(5000):
                    dst.write(f'{0x410000+i*2:#x}\t2\t1\t\tMOV\tnative\t\t\n')
                dst.write('0x430000\t2\t1\t\tMOV\tnative\t\t\n')
            pcs = {0x40ff00, 0x410000, 0x410101, 0x411f00, 0x41270e, 0x430000, 0x430002}
            self.assertEqual(set(t.sparse_sites(path, pcs)), {0x410000, 0x411f00, 0x41270e, 0x430000})


if __name__ == '__main__':
    unittest.main()
