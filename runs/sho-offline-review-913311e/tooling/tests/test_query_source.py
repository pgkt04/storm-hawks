"""Portable static source review. Only invented sites and literal strings."""
import hashlib
import json
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import package_review
import query_source as query


class Coordinates(unittest.TestCase):
    def test_exact_definition_lines_not_declarations_or_cross_domain_duplicates(self):
        symbol = 'op_MOV_1122334455667788'
        prefix = f'void {symbol}(Client& m,u32 pc,Word p0)'
        data = (prefix+';\n\n'+prefix+' {\n    transport(m,pc,p0);\n}\n').encode()
        self.assertEqual(package_review.kernel_rows('helpers', [('view.cpp', data)], 1),
                         f'helpers\t{symbol}\tview.cpp\t3\t5\n')
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            package_review.kernel_rows('active', [('a', data), ('b', data)], 2)
        with self.assertRaisesRegex(ValueError, 'missing'):
            package_review.kernel_rows('active', [('a', data[:-2])], 1)

    def test_branch_operation_binds_case_pc_not_destination(self):
        row = dict(line='2', va='0x3130', size='2', ops='3', kind='branch')
        src = ['// header', 'case 0x3130:', '// guest 0x3130 size=2 ops=3 kind=branch',
               'return branch(0x3100,0x3120,0x3132,op_JNZ_123456789abcdef0(m,0x3130,0x7u,0xffull));']
        got = query.statement(src, row)
        self.assertEqual(got['operands'], ['0x7u', '0xffull'])
        self.assertEqual(got['symbol'], 'op_JNZ_123456789abcdef0')
        for change in (dict(va='0x3120'), dict(ops='2'), dict(line='1'), dict(kind='native')):
            with self.assertRaises(ValueError):
                query.statement(src, row | change)
        src[-1] = src[-1].replace('m,0x3130', 'm,0x3120')
        with self.assertRaisesRegex(ValueError, 'operation PC'):
            query.statement(src, row)

    def test_listing_keeps_prior_fragments_and_stop_reason(self):
        site = dict(domain='mixed', path='review/mixed/review.cpp', mnemonic='CALL', kind='stop',
                    statement='return stop(0x1200,"CALL","indirect");', line=19, va='0x1200')
        definition = dict(path='review/mixed/review.cpp', line=82, source='void operation();')
        text = '\n'.join(query.listing(dict(labels=[], unresolved=[], targets=[], cases=[site], definitions=[definition])))
        self.assertIn('review/mixed/review.cpp:82\nvoid operation();', text)
        self.assertIn('19  0x1200', text)
        self.assertIn(site['statement'], text)

    def test_scope_join_uses_original_export_not_similar_roles(self):
        item = dict(scope='Demo', name='move', target='0x5400', line='6', source='exports')
        labels = [item, item | dict(source='slots'), item | dict(line='7', name='move2')]
        refs = [dict(source_line='2', export_line='6'), dict(source_line='3', export_line='')]
        use = dict(script='demo', qualified_scope='play', line='42', module='Demo', member='move',
                   record_file_offset='0x100', spelling='Demo.move', member_offset='4', call_offset='', candidate_phases='local')
        uses = [use, use | dict(member='mov', spelling='Demo.mov')]
        found, hits = query.select(labels, refs, uses, scope='play')
        self.assertEqual(found, [item])
        self.assertEqual([r['export_line'] for r in hits], ['6', ''])
        self.assertEqual(query.select(labels, refs, uses, name='Demo.mov')[0], [])
        self.assertEqual(query.select(labels, refs, uses, addresses={'0x5400'})[0], labels)
        with self.assertRaises(ValueError):
            query.select(labels, refs[::-1], uses, scope='play')


class ReviewSeal(unittest.TestCase):
    def setUp(self):
        directory = TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        (self.root/'review').mkdir()
        self.path = self.root/'demo.cpp'
        self.path.write_bytes(b'// declared source\n')
        source_hash = hashlib.sha256(self.path.read_bytes()).hexdigest()
        receipt = json.dumps(dict(snapshot_index_sha256='abc', files={'demo.cpp': source_hash}, live_clearance=False)).encode()
        (self.root/'source-manifest.json').write_bytes(receipt)
        catalog = json.dumps(dict(schema=1, scope='static-source-review', linked_index='abc', runtime_authority=False,
                                  observed_gameplay=False, source_manifest=hashlib.sha256(receipt).hexdigest(), files={})).encode()
        (self.root/'review/catalog.json').write_bytes(catalog)
        self.pin = hashlib.sha256(catalog).hexdigest()

    def test_moved_project_verifies_actual_compiler_inputs(self):
        kit = query.Project(self.root, self.pin)
        self.assertEqual(kit.verify()['compiler_inputs'], 1)
        (self.root/'extra.cpp').write_bytes(b'// outside receipt')
        with self.assertRaisesRegex(ValueError, 'unexpected'):
            kit.verify()
        self.path.write_bytes(b'// changed source\n')
        with self.assertRaisesRegex(ValueError, 'changed'):
            kit.code('demo.cpp')
        with self.assertRaisesRegex(ValueError, 'changed'):
            query.Project(self.root, '0'*64)

    def test_unowned_gap_data_and_unnamed_sites_do_not_gain_review_roots(self):
        kit = query.Project(self.root, self.pin)
        kit.locators = {'0x100': {'status': 'entry'}, '0x120': {'status': 'unowned'},
                        '0x130': {'status': 'gap'}, '0x140': {'status': 'data'}}
        kit.frontiers = {'0x100': {'first_stops': [], 'truncated': True, 'cut_edges': {'depth': 2}, 'states': 99}}
        result = kit.barriers(['0x100', '0x120', '0x130', '0x140', '0x150'])
        self.assertEqual(list(result['frontiers']), ['0x100'])
        self.assertEqual(result['excluded'], {'0x120': 'unowned', '0x130': 'gap', '0x140': 'data', '0x150': 'unnamed'})
        self.assertEqual(result['frontier_sources'], {})
        text = '\n'.join(query.listing(dict(result, labels=[], unresolved=[], targets=[], cases=[], definitions=[])))
        self.assertIn('search incomplete', text)
        self.assertIn('not evidence of a successful return', text)

    def test_no_case_fabricated_for_interior_or_disjoint_range(self):
        kit = query.Project(self.root, self.pin)
        for point in ('-1', '0x100000000'):
            with self.assertRaises(ValueError):
                query.address(point)
        with self.assertRaisesRegex(ValueError, 'nonlocal'):
            query.checked(kit.review, '../demo.cpp', hashlib.sha256(self.path.read_bytes()).hexdigest())
        with self.assertRaises(ValueError):
            query.at_line(['case 0x2000:'], 0)


if __name__ == '__main__':
    unittest.main()
