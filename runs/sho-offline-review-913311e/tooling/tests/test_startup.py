"""Synthetic TSV controls for the static startup queue. No image or guest input."""
import csv
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift'))
import startup

E, F, G = 0x694faa, 0x700000, 0x701000


def site(va, kind='native', target=None, *, size=1, owner=E, mnemonic=None, reason=''):
    return (hex(va), size, 4 if kind == 'switch' else 1, hex(owner) if owner else '', mnemonic or kind.upper(),
            kind, hex(target) if target is not None else '', reason)


class Startup(unittest.TestCase):
    def review(self, *sites, checkpoints=(), route=(), switches=None, **limits):
        with TemporaryDirectory() as tmp:
            def tsv(name, columns, data):
                path = Path(tmp) / name
                with path.open('w', newline='', encoding='utf-8') as stream:
                    writer = csv.writer(stream, delimiter='\t')
                    writer.writerow(columns.split())
                    writer.writerows(data)
                return path

            if switches is not None:
                (Path(tmp)/'switches.tsv').write_bytes(switches)
            return startup.analyze(
                tsv('sites.tsv', 'va size ops owner mnemonic kind target reason', sites),
                tsv('checkpoints.tsv', 'id phase image primary_va if_presented additional_evidence_vas path_condition_and_scope', checkpoints),
                tsv('route.tsv', 'script record_file_offset qualified_scope candidate_phases offset_target_pairs review_context', route),
                **limits)

    def test_indexed_branch_has_only_its_case_arms_and_separate_default(self):
        rows = [site(E, size=3, mnemonic='CMP'), site(E+3, 'branch', E+30, size=2, mnemonic='JA'),
                site(E+5, 'switch', size=7, mnemonic='JMP'), site(E+12, 'stop', reason='not a case'),
                site(E+20, 'stop', reason='first'), site(E+21, 'stop', reason='second'),
                site(E+30, 'stop', reason='default'), site(F, 'stop', owner=F, reason='foreign')]
        data = ('pc\towner\tcmp\tja\tdefault\treg\ttable\ttargets\n'
                f'{E+5:#x}\t{E:#x}\t{E:#x}\t{E+3:#x}\t{E+30:#x}\t0x0\t0x10000\t{E+20:#x},{E+21:#x},{E+20:#x}\n').encode()
        frontier = self.review(*rows, switches=data)['frontier']
        self.assertEqual([(x['reason'], x['steps']) for x in frontier['first_stops']],
                         [('default', 2), ('first', 3), ('second', 3)])
        for altered in (None, data[:-1], data.replace(hex(E+21).encode(), hex(F).encode()),
                        data.replace(hex(E+21).encode(), hex(E+19).encode()), data.replace(b'\t0x0\t', b'\t0x10\t')):
            with self.subTest(altered=altered), self.assertRaises(ValueError):
                self.review(*rows, switches=altered)
    def test_shared_callee_ret_has_two_distinct_resumes_and_one_shared_stop(self):
        result = self.review(
            site(E, 'branch', E+20, size=2, mnemonic='JNZ'),
            site(E+2, 'call', F, size=5), site(E+7, 'stop', reason='left'),
            site(E+20, 'call', F, size=5), site(E+25, 'stop', reason='right'),
            site(F, 'branch', F+6, size=2, owner=F, mnemonic='JZ'),
            site(F+2, 'stop', owner=F, reason='shared'), site(F+6, 'ret', owner=F))
        self.assertEqual([(r['rank'], r['steps'], r['reason']) for r in result['frontier']['first_stops']],
                         [(1, 3, 'shared'), (2, 4, 'left'), (3, 4, 'right')])

    def test_only_c_callbacks_share_the_initializer_resume(self):
        # A successful first return may enter the second callback. A failure
        # returns to its real caller. Neither path enters the thunk body.
        result = self.review(
            site(0x694d78, 'initializer', 0x695734, size=5, owner=0x694d78),
            site(0x694d7d, 'stop', owner=0x694d78, reason='caller'),
            site(0x694ec8, 'branch', 0x694fa9, mnemonic='JMP', owner=0x694ec8),
            site(0x694fa9, 'ret', owner=0x694ec8), site(E, 'call', 0x694d78, size=5),
            site(0x695734, 'stop', owner=0x695734, reason='unreachable'),
            site(0x6958aa, 'stop', owner=0x6958aa, reason='second'))
        stops = {s['reason']: s['pending_resumes'] for s in result['frontier']['first_stops']}
        self.assertEqual(stops, {'caller': [hex(E + 5)], 'second': [hex(E + 5), '0x694d7d']})

    def test_timestamp_lowering_is_not_an_active_clock(self):
        for kind in ('native', 'stop'):
            paths = self.review(site(E, kind, size=2, mnemonic='RDTSC', reason='instruction:RDTSC' if kind == 'stop' else ''),
                                site(E+2, 'stop', reason='past clock'))
            stop, = paths['frontier']['first_stops']
            self.assertEqual((stop['va'], stop['cause']),
                             (hex(E), 'missing-cpu-feature' if kind == 'native' else 'emitted-stop'))

    def test_repeating_string_has_a_finite_exit(self):
        for name in ('CMPSB.REPE', 'MOVSB.REP', 'MOVSD.REP', 'STOSW.REP', 'STOSD.REP'):
            size = 3 if name == 'STOSW.REP' else 2
            result = self.review(site(E, 'branch', E, mnemonic=name, size=size),
                                 site(E+size, 'data', size=5), site(E+size+5, 'stop', reason='after'))
            stop, = result['frontier']['first_stops']
            self.assertEqual((stop['reason'], stop['steps']), ('after', 2), name)

    def test_same_service_requires_the_qualified_call_not_just_a_valid_callee(self):
        caller, approved, owner, service = 0x622070, 0x622119, 0x7b2480, 0x7b2495
        rows = [site(caller, 'branch', approved, owner=caller, size=2, mnemonic='JNZ'),
                site(caller+2, 'call', owner, owner=caller, size=5, mnemonic='CALL'),
                site(approved, 'call', owner, owner=caller, size=5, mnemonic='CALL'),
                site(E, 'call', caller, size=5, mnemonic='CALL'),
                site(owner, 'branch', service, owner=owner, mnemonic='JMP'),
                site(service, 'service', 0x694fd8, owner=owner, size=5, mnemonic='CALL'),
                site(service+5, 'stop', owner=owner, reason='after approved call')]
        stops = self.review(*rows)['frontier']['first_stops']
        self.assertEqual([(r['cause'], r['pending_resumes'][-1]) for r in stops],
                         [('wrong-parent', hex(caller+7)), ('emitted-stop', hex(approved+5))])
        self.assertFalse(startup.parent_matches(lambda pc: None, {}, (), {approved: caller}))

    def test_known_leaf_does_not_replace_required_ordinary_ancestors(self):
        calls = {pc: dict(kind='call', size='5', owner=hex(home), target=hex(target))
                 for pc, home, target in ((0x694e24, 0x694ce9, 0x4014b0), (0x401611, 0x4014b0, 0x42f170),
                                         (0x42f1a3, 0x42f170, 0x623e00), (0x88f112, 0x88f100, 0x623e00))}
        def matches(*stack):
            return startup.parent_matches(calls.get, {'owner': '0x623e00'}, stack, startup.PARENTS[0x623e4f])
        self.assertTrue(matches(0x88f117))
        self.assertTrue(matches(0x694e29, 0x401616, 0x42f1a8))
        self.assertFalse(matches(0x42f1a8))
        self.assertFalse(matches(0x694e29, 0x401605, 0x42f1a8))
        self.assertFalse(matches(0x88f117, 0x694e29, 0x401616, 0x42f1a8))
        calls[0x401611]['target'] = '0x42b310'
        self.assertFalse(matches(0x694e29, 0x401616, 0x42f1a8))

    def test_vector_prefix_requires_both_outer_ordinary_frames(self):
        edges = {pc: dict(owner=hex(owner), kind='call', size='5', target=hex(target)) for pc, owner, target in (
            (0x6237e6, 0x6236e0, 0x6234c0), (0x623572, 0x6234c0, 0x622070), (0x62212f, 0x622070, 0x7b2800))}
        def matches(*stack):
            return startup.parent_matches(edges.get, {'owner': '0x7b2800'}, stack, startup.PARENTS[0x7b2822])
        self.assertTrue(matches(0x466005, 0x6237eb, 0x623577, 0x622134))
        self.assertFalse(matches(0x623577, 0x622134))
        self.assertFalse(matches(0x6237eb, 0x6231f8, 0x622134))
        self.assertFalse(matches(0x6237eb, 0x623577, 0x6221b6))

    def test_paired_publication_cannot_be_seeded_as_a_plain_literal(self):
        ctor = 0x68b550
        second = 0x68b5d2
        graph = (site(ctor, 'branch', second, owner=ctor, mnemonic='JMP'),
                 site(second, 'service', 0x694fd8, size=5, owner=ctor, mnemonic='CALL'),
                 site(second+5, 'stop', owner=ctor, reason='after pair'))
        isolated = self.review(*graph, site(E, 'call', ctor, size=5))
        self.assertEqual(isolated['frontier']['first_stops'][0]['cause'], 'missing-parent')
        for displacement in (69, 70):
            nested = self.review(*graph, site(E, size=5), site(E+5, 'call', F, size=5),
                                 site(F, 'branch', F+displacement, owner=F, mnemonic='JMP'),
                                 site(F+displacement, 'call', ctor, owner=F, size=5))
            stop, = nested['frontier']['first_stops']
            self.assertEqual(stop['va'], hex(second+5 if displacement == 70 else second))

    def test_register_effect_is_local_not_an_indirect_transfer(self):
        result = self.review(site(E, 'bind', size=6, mnemonic='MOV'),
                             site(E+6, 'invoke', size=2, mnemonic='CALL'),
                             site(E+8, 'stop', reason='real stop'))
        stop, = result['frontier']['first_stops']
        self.assertEqual((stop['reason'], stop['steps']), ('real stop', 2))

    def test_nested_calls_resume_only_after_full_return(self):
        for terminal in ('stop', 'ret'):
            with self.subTest(terminal=terminal):
                result = self.review(
                    site(E, 'call', F, size=5), site(E+5, 'stop', reason='outer'),
                    site(F, 'call', G, size=5, owner=F), site(F+5, 'ret', owner=F),
                    site(G, terminal, owner=G, reason='inner' if terminal == 'stop' else ''))
                stop, = result['frontier']['first_stops']
                expected = ('outer', 4) if terminal == 'ret' else ('inner', 2)
                self.assertEqual((stop['reason'], stop['steps']), expected)

    def test_never_skip_opaque_or_nonentry_call(self):
        for target, owner, cause in [(None, F, 'indirect-call'), (F, None, 'not-function-entry'),
                                     (F, E, 'not-function-entry'), (F+1, F, 'unlisted-call')]:
            with self.subTest(target=target, owner=owner):
                result = self.review(site(E, 'call', target, size=5), site(E+5, 'stop', reason='late'),
                                     site(F, 'ret', size=3, owner=owner))
                stop, = result['frontier']['first_stops']
                self.assertEqual((stop['va'], stop['cause']), (hex(E), cause))

    def test_return_does_not_bridge_gap_to_next_row(self):
        result = self.review(site(E, 'call', F, size=5), site(E+6, 'stop', reason='late'),
                             site(F, 'ret', owner=F))
        stop, = result['frontier']['first_stops']
        self.assertEqual((stop['cause'], stop['destination']), ('unlisted-resume', hex(E+5)))

    def test_branch_to_interior_and_unconditional_jump(self):
        result = self.review(site(E, 'branch', E+1, size=2, mnemonic='JBE'),
                             site(E+2, 'branch', E+8, size=2, mnemonic='JMP'),
                             site(E+4, 'stop', reason='not-taken'), site(E+8, 'ret'),
                             site(E+9, 'stop', reason='after-ret'))
        stop, = result['frontier']['first_stops']
        self.assertEqual((stop['cause'], stop['destination']), ('unlisted-branch', hex(E+1)))
        self.assertEqual(result['frontier']['states'], 3)

    def test_tail_and_ownership_boundaries(self):
        for mnemonic, owner, blocked in [('JMP', F, False), ('JMP', F-1, True), ('JNZ', F, True)]:
            result = self.review(site(E, 'branch', F, mnemonic=mnemonic), site(E+1, 'ret'),
                                 site(F, 'stop', owner=owner, reason='destination'))
            stop, = result['frontier']['first_stops']
            self.assertEqual(stop['cause'], 'cross-owner-branch' if blocked else 'emitted-stop')
        for target in [site(E+1, owner=F), site(E+1, owner=None)]:
            result = self.review(site(E), target)
            self.assertEqual(result['frontier']['first_stops'][0]['cause'], 'cross-owner-fallthrough')

    def test_policy_is_image_qualified_and_seeds_are_not_edges(self):
        for decision in ('gated', 'unsupported'):
            with self.subTest(decision=decision):
                result = self.review(site(E), site(E+1), site(E+2, 'stop', reason='later'), checkpoints=[
                    ('later', 'frame', 'sho', f'{E+2:x}', 'reached', '-', 'marker'),
                    ('foreign', 'startup', 'event', f'{E:x}', 'gated', '-', 'other image'),
                    ('boundary', 'startup', 'sho', f'{E+1:x}', decision, f'{E:x}', 'conditional')])
                stop, = result['frontier']['first_stops']
                self.assertEqual((stop['checkpoint'], stop['cause']), ('boundary', 'policy-' + decision))
                foreign, boundary, later = result['checkpoint_review']
                self.assertEqual(foreign['mapping'], 'other-image')
                self.assertEqual(boundary['entry_walk_steps'], 1)
                self.assertNotIn('entry_walk_steps', later)
                self.assertEqual(later['site']['reason'], 'later')

    def test_script_ranks_preserve_distinct_callbacks_and_group_split_evidence(self):
        result = self.review(site(E, 'ret'), route=[
            ('a.pyc', '0x50', 'exit', 'branch_login_or_exit', '1:logout', 'alternative'),
            ('a.pyc', '0x40', 'spawn', '04_spawn', '1:create', 'conditional'),
            ('a.pyc', '0x10', 'lambda', '01_init', '2:load', 'first'),
            ('a.pyc', '0x12', 'lambda', '01_init', '2:load', 'second'),
            ('a.pyc', '0x40', 'spawn', '04_spawn', '5:fix', 'on success')])
        seeds = result['script_review']
        self.assertEqual([r['record_file_offset'] for r in seeds], ['0x10', '0x12', '0x40', '0x50'])
        self.assertEqual([e['offset_target_pairs'] for e in seeds[2]['evidence']], ['1:create', '5:fix'])
        self.assertEqual(seeds[-1]['review_phase'], 'alternative')

    def test_later_phase_seeds_do_not_escape_the_entry_gate(self):
        name, va = startup.PHASES[0]
        result = self.review(site(va, 'stop', owner=va, reason='other'),
                             site(E, 'stop', reason='first'))
        self.assertEqual([s['reason'] for s in result['frontier']['first_stops']], ['first'])
        phase = result['native_review'][0]
        self.assertEqual(phase['name'], name)
        self.assertTrue(phase['review_only'])
        self.assertEqual(phase['first_stops'][0]['reason'], 'other')
        self.assertTrue(result['native_review'][1]['unresolved'])

    def test_services_are_not_host_transfers_or_proof_of_play(self):
        result = self.review(site(E, 'service', size=6), site(E+6, 'stop', reason='unavailable'))
        self.assertEqual(result['frontier']['first_stops'][0]['reason'], 'unavailable')
        self.assertEqual(result['frontier']['first_stops'][0]['steps'], 1)

    def test_recursion_has_explicit_bounds_not_fabricated_stops(self):
        for limits, cutoff in [({'max_depth': 2}, 'depth'), ({'max_states': 2}, 'states')]:
            result = self.review(site(E, 'call', E), site(E+1, 'stop', reason='late'), **limits)
            frontier = result['frontier']
            self.assertTrue(frontier['truncated'])
            self.assertEqual(frontier['cut_edges'], {cutoff: 1})
            self.assertEqual(frontier['first_stops'], [])

    def test_paths_disambiguate_same_callee_with_two_different_pending_returns(self):
        records = [site(E, 'branch', E+20, size=2, mnemonic='JNZ'),
                   site(E+2, 'call', F, size=5), site(E+7, 'stop', reason='left'),
                   site(E+20, 'call', F, size=5), site(E+25, 'stop', reason='right'),
                   site(F, 'branch', F+6, size=2, mnemonic='JZ', owner=F),
                   site(F+2, 'stop', reason='shared', owner=F), site(F+6, 'ret', owner=F)]
        lookup = {r[0]: dict(zip(startup.FIELDS, map(str, r), strict=True)) for r in records}

        def at(va):
            return lookup.get(hex(va))

        report = startup.walk(at, {}, 64, 4, paths=True)
        shared, left, right = report['first_stops']
        self.assertEqual(shared['path'], list(map(hex, [E, E+2, F, F+2])))
        self.assertEqual(shared['pending_resumes'], [hex(E+7)])
        self.assertEqual(left['path'], list(map(hex, [E, E+2, F, F+6, E+7])))
        self.assertEqual(right['path'], list(map(hex, [E, E+20, F, F+6, E+25])))
        for r in report['first_stops']:
            self.assertEqual(len(r.pop('path')), r['steps']+1)
        self.assertEqual(report, startup.walk(at, {}, 64, 4))
        limited = startup.walk(at, {}, 2, 4, paths=True)
        self.assertTrue(limited['truncated'])
        self.assertEqual(limited['first_stops'], [])

    def test_listing_must_have_unambiguous_pe_root(self):
        for rows in [(site(E+1),), (site(E, size=2), site(E+1)), (site(E+1), site(E))]:
            with self.assertRaises(ValueError):
                self.review(*rows)


if __name__ == '__main__':
    unittest.main()
