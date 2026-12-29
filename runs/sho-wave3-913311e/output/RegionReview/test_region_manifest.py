"""Synthetic controls for region_manifest; invented addresses and bytes, no game input."""
import contextlib
import copy
import hashlib
import importlib.util
import io
import json
import tempfile
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location('region_manifest', HERE/'region_manifest.py')
rm = importlib.util.module_from_spec(spec)
spec.loader.exec_module(rm)


def rows(columns, *values):
    return [dict(zip(columns, map(str, v))) for v in values]


def world():
    image = bytearray(0x1060)
    for site, target in ((0x40100b, 0x401050), (0x401030, 0x401020)):
        image[site-0x400000:site-0x400000+5] = b'\xe8' + (target-site-5).to_bytes(4, 'little', signed=True)
    image[0x103e:0x1040] = b'\xff\xd0'
    return {
        'functions': rows(rm.W0_COLUMNS,
            ('00401000', 'a', 0, 'DEFAULT', 28, '00401000-0040100f;00401014-0040101f'),
            ('00401020', 'b', 0, 'DEFAULT', 8, '00401020-00401027'),
            ('00401028', 'Unwind@00401028', 0, 'ANALYSIS', 8, '00401028-0040102f'),
            ('00401030', 'd', 0, 'DEFAULT', 16, '00401030-0040103f'),
            ('00401050', 't', 1, 'DEFAULT', 6, '00401050-00401055')),
        'regions': rows(rm.REGION_COLUMNS,
            ('00401000', 'blocked', 2, 28, 28, 0, 5, 1), ('00401020', 'leaf_candidate', 1, 8, 8, 0, 3, 0),
            ('00401028', 'blocked', 1, 8, 8, 0, 3, 0), ('00401030', 'blocked', 1, 16, 16, 0, 5, 2),
            ('00401050', 'blocked', 1, 6, 6, 0, 1, 0)),
        'intervals': rows(rm.INTERVAL_COLUMNS,
            ('0x401000', '0x401010', 16, 'w0_body'), ('0x401010', '0x401014', 4, 'cont_body'), ('0x401014', '0x401028', 20, 'w0_body'),
            ('0x401028', '0x401030', 8, 'w0_unwind'), ('0x401030', '0x401040', 16, 'w0_body'), ('0x401040', '0x401050', 16, 'pad_cc'),
            ('0x401050', '0x401056', 6, 'w0_thunk'), ('0x401056', '0x401060', 10, 'residual')),
        'flow': rows(rm.FLOW_COLUMNS,
            ('0040100b', 3, 'CALL', 'CALL', '00401000', '00401050'), ('00401030', 3, 'CALL', 'CALL', '00401030', '00401020'),
            ('00401035', 1, 'INT3', 'CALLIND', '00401030', '-'), ('0040103e', 3, 'CALL', 'CALLIND', '00401030', '-'),
            ('00401058', 0, 'RET', 'RETURN', '-', '-')),
        'cuts': rows(rm.CUT_COLUMNS, ('0x401000', '0x40100b', '0x401050 synthetic', '0x401010', '0x401014', 4)),
        'trials': rows(rm.TRIAL_COLUMNS, ('0x40100b', '0x401000', '0x401010', '0x401014', 'consistent', 4)),
        'selected': [{'function': '0x401020', 'start': '0x401020', 'end_exclusive': '0x401028'}],
        'facts': {'census_internal': 5, 'op_sites': {'CALL': 2, 'CALLIND': 2, 'RETURN': 1}, 'text': (0x401000, 0x401060),
                  'tiers': {'T0_text': 96, 'T1_minus_padding_and_tables': 80, 'T2_minus_compiler_exception_code': 72},
                  'w0_records': {'w0_body': 3, 'w0_unwind': 1, 'w0_thunk': 1}},
        'image': bytes(image)}


def failed(w):
    gates, report, manifest = rm.compare(**w)
    return {g['gate']: g['detail'] for g in gates if not g['pass']}, report, manifest


class Controls(unittest.TestCase):
    def setUp(self):
        self.w = copy.deepcopy(world())

    def only(self, *names):
        bad, report, manifest = failed(self.w)
        self.assertEqual(set(bad), set(names))
        return bad, report, manifest

    def test_clean_input_has_named_denominators(self):
        _, report, manifest = self.only()
        table = {(r['numerator'], r['denominator']): (r['in_scope_bytes'], r['denominator_bytes']) for r in report['coverage']}
        self.assertEqual(table['W0_bodies', 'T0_text'], (66, 96))
        self.assertEqual(table['W0_bodies', 'T2_minus_compiler_exception_code'], (58, 72))
        self.assertEqual(table['W2_selected', 'W0_bodies_only'], (8, 66))
        self.assertEqual([r[10] for r in manifest], ['conditional'] + ['as_exported']*4)
        self.assertEqual([(r['callee'], r['ends_fragment'], r['in_cut_table']) for r in report['fragment_ends_at_call']],
                         [('0x401050', 1, True), ('indirect', 1, False)])
        self.assertEqual(report['non_call_instructions_with_call_ops'], {'0x401030': ['00401035:INT3']})

    def test_one_sided_tail_loss(self):
        del self.w['regions'][-2:]
        shape = self.only('region_keys_equal_w0')[0]['region_keys_equal_w0']
        self.assertEqual((shape['missing'], shape['position']), (2, 'tail'))

    def test_equal_loss_on_both_sides_needs_independent_total(self):
        del self.w['functions'][-1], self.w['regions'][-1]
        bad = self.only('w0_rows_match_census', 'w0_kinds_match_coverage', 'w0_bytes_equal_interval_labels')[0]
        self.assertNotIn('region_keys_equal_w0', bad)

    def test_filtered_subset_names_its_condition(self):
        self.w['regions'] = [r for r in self.w['regions'] if r['fragments'] == '1']
        shape = self.only('region_keys_equal_w0')[0]['region_keys_equal_w0']
        self.assertEqual(shape['explained_by'], ['cut_after_call', 'multiple_fragments'])

    def test_equal_counts_with_different_keys(self):
        self.w['regions'][1]['entry_va'] = '00401022'
        bad = self.only('region_keys_equal_w0', 'selection_equals_unblocked_regions')[0]
        self.assertEqual((bad['region_keys_equal_w0']['missing'], bad['region_keys_equal_w0']['extra']), (1, 1))

    def test_same_clip_in_both_extents(self):
        self.w['functions'][3].update(body_byte_count='14', inclusive_ranges='00401030-0040103d')
        self.w['regions'][3].update(body_bytes='14', covered_bytes='14')
        self.only('flow_owner_matches_w0', 'w0_bytes_equal_interval_labels')

    def test_interval_gap_and_short_tail(self):
        middle, tail = copy.deepcopy(self.w), self.w
        del middle['intervals'][5]
        self.assertIn('intervals_tile_text', failed(middle)[0])
        del tail['intervals'][-1]
        self.assertIn('intervals_tile_text', failed(tail)[0])

    def test_flow_tail_loss_and_lost_call(self):
        lost = copy.deepcopy(self.w)
        del self.w['flow'][-1]
        self.only('flow_ops_match_summary')
        del lost['flow'][1]
        self.assertEqual(set(failed(lost)[0]), {'flow_ops_match_summary', 'call_instructions_match_regions'})

    def test_cut_and_trial_rows_are_complete(self):
        no_trial = copy.deepcopy(self.w)
        no_trial['trials'] = []
        self.assertEqual(set(failed(no_trial)[0]), {'trial_rows_equal_cut_rows'})
        # A second fragment-ending call to a listed callee must also have a cut row.
        self.w['flow'][3].update(site_va='0040103b', op='CALL', target_va='00401050')
        image = bytearray(self.w['image'])
        image[0x103b:0x1040] = b'\xe8' + (0x10).to_bytes(4, 'little')
        self.w['image'] = bytes(image)
        self.w['facts']['op_sites'] = {'CALL': 3, 'CALLIND': 1, 'RETURN': 1}
        self.only('cut_rows_equal_fragment_ends')

    def test_partial_and_foreign_selection(self):
        self.w['selected'][0]['end_exclusive'] = '0x401024'
        self.only('selection_contains_whole_bodies')
        self.w['selected'][0]['end_exclusive'] = '0x401030'
        with self.assertRaises(rm.Malformed):
            rm.compare(**self.w)

    def test_call_target_disagrees_with_image(self):
        self.w['flow'][1]['target_va'] = '00401028'
        self.only('direct_calls_match_image')

    def test_ratio_counts_overlap_once_and_rejects_outside_bytes(self):
        self.assertEqual(rm.coverage([(0, 8), (4, 10)], [(0, 20)])['numerator'], 10)
        for numerator, denominator in (([(0, 8)], [(4, 20)]), ([], [])):
            with self.assertRaises(rm.Malformed):
                rm.coverage(numerator, denominator)

    def test_files_exit_codes(self):
        with tempfile.TemporaryDirectory(dir=HERE) as t:
            root = Path(t)
            w0, w2, image = root/'w0', root/'w2', root/'image'
            w = self.w
            image.write_bytes(w['image'])
            tables = {w0/'client-functions.tsv': 'functions', w2/'derived/inventory/regions.tsv': 'regions',
                      w2/'derived/inventory/flow_sites.tsv': 'flow', w2/'derived/coverage/intervals.tsv': 'intervals',
                      w2/'derived/coverage/cut_ranges.tsv': 'cuts', w2/'checks/return-hypothesis.tsv': 'trials'}
            for path, name in tables.items():
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text('\n'.join('\t'.join(r) for r in [list(w[name][0])] + [list(r.values()) for r in w[name]]) + '\n', newline='\n')
            sha = lambda p: hashlib.sha256(p.read_bytes()).hexdigest()
            pe, fn, facts = sha(image), sha(w0/'client-functions.tsv'), w['facts']
            (w2/'derived/regions/selected').mkdir(parents=True)
            for path, value in {
                    w0/'client-census.json': {'sha256': pe, 'functionStats': {'internal': 5}},
                    w2/'derived/inventory/flow_summary.json': {'w0_sha256': fn, 'op_sites': facts['op_sites']},
                    w2/'derived/coverage/coverage.json': {'text_half_open': ['0x401000', '0x401060'], 'tiers': facts['tiers'],
                        'entries': {'w0_records': facts['w0_records']}, 'inputs': {'sho.exe': pe, 'client-functions.tsv': fn}},
                    w2/'derived/regions/selected/coverage.json': {'image_sha256': pe, 'regions': w['selected']}}.items():
                path.write_text(json.dumps(value))

            def run():
                with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(io.StringIO()) as err:
                    return rm.main(['--w0', str(w0), '--w2', str(w2), '--image', str(image), '--out', str(root/'out')]), err.getvalue()
            self.assertEqual(run()[0], 0)
            regions = w2/'derived/inventory/regions.tsv'
            whole = regions.read_bytes()
            regions.write_bytes(whole[:whole[:-1].rindex(b'\n')+1])  # row boundary: parses, gate must catch
            self.assertEqual(run()[0], 1)
            regions.write_bytes(whole[:-3])  # inside a row
            code, message = run()
            self.assertEqual(code, 2)
            self.assertIn('unterminated', message)
            regions.write_bytes(whole)
            functions = w0/'client-functions.tsv'
            functions.write_bytes(functions.read_bytes().replace(b'\tb\t', b'\tz\t'))
            code, message = run()
            self.assertEqual(code, 2)
            self.assertIn('functions digest', message)


if __name__ == '__main__':
    unittest.main()
