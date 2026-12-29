"""Synthetic metadata-only controls; no guest bytes, addresses, or execution."""

import itertools
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))  # own trusted checker, including under -I
from alias_guard import audit


NAMES = {(0, 4): 'G0', (0, 2): 'G0W', (0, 1): 'G0L', (1, 1): 'G0H', (4, 4): 'G1'}


def r(off, width):
    return ['register', off, width]


def u(off, width):
    return ['unique', off, width]


def copy(dst, source=None):
    return ['COPY', dst, [source if source is not None else ['const', 0, dst[2]]]]


def run(*blocks, names=NAMES):
    rows = [[i, 1, 'SYNTH', block] for i, block in enumerate(blocks)]
    return audit(rows, names, 0, len(rows), all_reads=True)


def fragments(read):
    return [(p['span'], p['relation'], p.get('writer', {}).get('op')) for p in read['sources']]


class AliasControls(unittest.TestCase):
    def test_all_pairs_of_writes_then_read_use_most_recent_lane(self):
        # Independent mask oracle: remove all lanes covered by the second write
        # from the first write. Checks sources, not just whether overlap exists.
        def mask(view):
            off, width = view
            return ((1 << width) - 1) << off

        for a, b, c in itertools.product(NAMES, repeat=3):
            with self.subTest(first=a, second=b, read=c):
                report = run([copy(r(*a))], [copy(r(*b))], [copy(u(0, c[1]), r(*c))])
                self.assertEqual(report['status'], 'traced')
                masks = {}
                for part in report['reads'][0]['sources']:
                    lo, hi = part['span']
                    writer = part.get('writer', {}).get('va', 'entry')
                    part_mask = mask((lo, hi - lo))
                    self.assertEqual(masks.get(writer, 0) & part_mask, 0)
                    masks[writer] = masks.get(writer, 0) | part_mask
                am, bm, cm = map(mask, (a, b, c))
                self.assertEqual(masks, {k: v for k, v in
                                 [(0, am & ~bm & cm), (1, bm & cm), ('entry', cm & ~(am | bm))] if v})
                alias = bool((am & ~bm & cm and a != c) or (bm & cm and b != c))
                self.assertEqual(report['counts']['alias_reads'], int(alias))

    def test_high_write_does_not_clobber_unwritten_exit_bytes(self):
        report = run([copy(r(1, 1))], [copy(u(16, 4), r(0, 4))])
        self.assertEqual(fragments(report['reads'][0]),
                         [([0, 1], 'live-in', None), ([1, 2], 'narrower-write', 0), ([2, 4], 'live-in', None)])
        self.assertEqual(report['narrow_writes'][0]['view'], 'G0H')
        self.assertCountEqual(report['narrow_writes'][0]['containing'], ['G0', 'G0W'])
        self.assertEqual([x['span'] for x in report['exit_register_writes']], [[1, 2]])

    def test_overlapping_live_in_views_without_a_prior_write(self):
        report = run([copy(u(96, 1), r(1, 1)), copy(u(104, 2), r(0, 2)), copy(u(112, 4), r(0, 4))])
        self.assertEqual(report['counts']['alias_reads'], 0)
        self.assertEqual([(o['byte'], [v['name'] for v in o['views']]) for o in report['entry_overlaps']],
                         [(0, ['G0W', 'G0']), (1, ['G0W', 'G0', 'G0H'])])
        self.assertEqual(report['entry_overlaps'][1]['views'][-1]['first_read'], [0, 0, 0])

    def test_kill_separates_entry_and_post_write_views(self):
        report = run([copy(u(96, 4), r(0, 4)), copy(r(1, 1)), copy(u(104, 1), r(1, 1))])
        self.assertNotIn('entry_overlaps', report)
        self.assertEqual(fragments(report['reads'][-1]), [([1, 2], 'exact', 1)])

    def test_reads_before_output_and_unique_snapshot_survives_clobber(self):
        # Synthetic same-op overlap via narrowing; then overwrite the supplying
        # register. The previously captured temporary still comes from op 2.
        report = run([copy(r(0, 4)),
                      ['SUBPIECE', r(1, 1), [r(0, 4), ['const', 2, 4]]],
                      copy(u(0, 1), r(1, 1)), copy(r(1, 1)), copy(r(0, 1), u(0, 1))])
        self.assertEqual(report['status'], 'traced')
        origins = [fragments(e) for e in report['reads']]
        self.assertEqual(origins, [[([0, 4], 'exact', 0)], [([1, 2], 'exact', 1)], [([0, 1], 'exact', 2)]])
        self.assertEqual(report['same_op_overlaps'], [dict(va=0, op=1, opcode='SUBPIECE', operand=0,
                                                         input=r(0, 4), output=r(1, 1), intersection=[1, 2])])
        self.assertEqual([x['writer']['op'] for x in report['exit_register_writes']], [4, 3, 0])

    def test_unique_partial_overlap_needs_actual_byte_storage(self):
        report = run([copy(u(12, 4)), copy(u(16, 2)), copy(r(0, 4), u(14, 4))])
        self.assertEqual(fragments(report['reads'][0]),
                         [([14, 16], 'partial-overlap', 0), ([16, 18], 'narrower-write', 1)])
        self.assertEqual(report['counts']['alias_reads'], 1)

    def test_unique_hole_does_not_default_to_zero(self):
        report = run([copy(u(16, 2)), copy(r(0, 4), u(16, 4))])
        self.assertEqual(report['status'], 'blocked')
        self.assertNotIn('exit_register_writes', report)
        problem, = report['issues']
        self.assertEqual(problem['code'], 'unique-read-before-definition')
        self.assertEqual(fragments(problem), [([16, 18], 'narrower-write', 0), ([18, 20], 'undefined', None)])

    def test_unique_does_not_cross_instructions_or_address_spaces(self):
        for report in (run([copy(u(0, 4))], [copy(r(4, 4), u(0, 4))]),
                       run([copy(r(0, 4)), copy(r(4, 4), u(0, 4))]),
                       run([copy(u(0, 4), u(0, 4))])):
            with self.subTest(report=report):
                issue, = report['issues']
                self.assertEqual(issue['code'], 'unique-read-before-definition')
                self.assertEqual(fragments(issue), [([0, 4], 'undefined', None)])

    def test_redefinition_valid_and_most_recent(self):
        block = [copy(u(48, 4)), copy(u(48, 4)), copy(r(4, 4), u(48, 4))]
        report = run(block, block)
        self.assertEqual([(x['sources'][0]['writer']['va'], x['sources'][0]['writer']['op'])
                          for x in report['reads']], [(0, 1), (1, 1)])

    def test_refuse_control_userops_and_empty_not_just_unknown_registers(self):
        cases = [([], 'no-listed-effects'),
                 ([['BRANCH', None, [['const', 1, 4]]]], 'local-pcode-control'),
                 ([['CBRANCH', None, [['ram', 8, 4], r(0, 1)]]], 'control-boundary'),
                 ([['CALLOTHER', None, [['const', 0, 4]]]], 'opaque-userop'),
                 ([copy(r(0x280, 4))], 'register-outside-scope'),
                 ([copy(r(2, 2))], 'register-outside-scope'),
                 ([['UNMODELED', r(0, 4), []]], 'unmodeled-op'),
                 ([copy(r(0, 4), r(1, 1))], 'unsupported-effect-shape'),
                 ([copy(r(0, 4), ['space', 'rom', 0])], 'unsupported-node')]
        for ops, expected in cases:
            with self.subTest(expected=expected, ops=ops):
                report = run([copy(r(0, 4))], ops, names={**NAMES, (0x280, 4): 'eflags'})
                self.assertEqual(report['issues'][0]['code'], expected)
                self.assertNotIn('reads', report)

    def test_exact_span_required(self):
        ops = [copy(r(0, 4))]
        for rows in ([[0, 3, 'SYNTH', ops]], [[1, 1, 'SYNTH', ops]],
                     [[0, 1, 'SYNTH', ops], [0, 1, 'SYNTH', ops]], [[0, 1, 'SYNTH', ops]], []):
            with self.subTest(rows=rows):
                report = audit(rows, NAMES, 0, 2)
                self.assertEqual(report['issues'][0]['code'], 'non-exact-coverage')


if __name__ == '__main__':
    unittest.main()
