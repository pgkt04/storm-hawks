"""Synthetic static evidence only. No binaries, project data or guest code."""

from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from flow_adapter import declarations, frontier, reviewed, sparse_sites


# Two callers of one imported-service wrapper. The second continuation must
# not be lost by deduplicating on PC rather than (PC, pending return stack).
ROWS = b'''va\tsize\tops\towner\tmnemonic\tkind\ttarget\treason
0x100\t5\t3\t0x100\tCALL\tcall\t0x200\t
0x105\t5\t3\t0x100\tCALL\tcall\t0x200\t
0x10a\t2\t2\t0x100\tJZ\tbranch\t0x110\t
0x10c\t2\t2\t0x100\tCALL\tstop\t\tnot-near-direct-call
0x110\t1\t1\t0x100\tINT3\tstop\t\texception
0x200\t6\t4\t0x200\tCALL\tstop\t\timport:KERNEL32.dll!GetTickCount
0x206\t1\t3\t0x200\tRET\tret\t\t'''
EXACT = {'pc': '0x200', 'service': 'tick_count', 'import': 'KERNEL32.dll!GetTickCount',
         'owner': '0x200', 'slot': '0x8a4098', 'resume': '0x206', 'resume_owner': '0x200'}
REQUEST = declarations(['200:tick_count:8a4098'])


class FrontierTest(unittest.TestCase):
    def test_contextual_call_return_and_no_global_permission(self):
        lookup = sparse_sites(ROWS)
        result = frontier(lookup, {0x200: EXACT}, REQUEST, root=0x100)
        self.assertEqual([(s['va'], s['reason'], s['steps']) for s in result['unresolved']],
                         [('0x10c', 'not-near-direct-call', 7), ('0x110', 'exception', 7)])
        self.assertEqual(result['assumed_returns'][0]['resume'], '0x206')
        closed = frontier(lookup, {0x200: EXACT}, {}, root=0x100)
        self.assertEqual([(s['va'], s['cause'], s['pending_resumes']) for s in closed['unresolved']],
                         [('0x200', 'undeclared-service', ['0x105'])])

    def test_bad_declarations_never_reach_ret(self):
        for request, cause in [('200:tick_count', 'missing-iat'),
                               ('200:tick_count:8a408c', 'iat-mismatch'),
                               ('200:tick_count_extra:8a4098', 'service-tag-mismatch')]:
            with self.subTest(request=request):
                self.check_blocked(ROWS, {0x200: EXACT}, declarations([request]), cause)
        with self.assertRaises(ValueError):
            declarations(['200:tick_count:8a4098', '0x200:thread_id:8a408c'])

    def check_blocked(self, rows, evidence, request, expected):
        result = frontier(sparse_sites(rows), evidence, request, root=0x100)
        self.assertEqual(result['assumed_returns'], [])
        self.assertEqual([(s['va'], s['cause']) for s in result['unresolved']], [('0x200', expected)])

    def test_no_name_or_pc_only_admission(self):
        self.check_blocked(ROWS, {}, REQUEST, 'unknown-external')
        self.check_blocked(ROWS, {0x200: dict(EXACT, slot='')}, REQUEST, 'missing-iat')
        self.check_blocked(ROWS, {0x200: dict(EXACT, resume='0x207')}, REQUEST, 'site-mismatch')
        self.check_blocked(ROWS.replace(b'KERNEL32.dll!', b'other.dll!'),
                           {0x200: EXACT}, REQUEST, 'site-mismatch')
        self.check_blocked(ROWS.replace(b'0x206\t1\t3\t0x200', b'0x206\t1\t3\t0x206'),
                           {0x200: EXACT}, REQUEST, 'invalid-service-resume')
        self.check_blocked(ROWS.replace(b'0x206\t', b'0x207\t'),
                           {0x200: EXACT}, REQUEST, 'invalid-service-resume')
        with self.assertRaises(ValueError):
            reviewed(b'pc\tservice\tslot\n0x200\ttick_count\t0x8a4098\n')

    def test_declaration_does_not_override_other_stops(self):
        for old, new, cause in [(b'CALL\tstop', b'JMP\tstop', 'not-direct-iat-call'),
                                (b'6\t4', b'2\t4', 'not-direct-iat-call'),
                                (b'import:', b'offline:', 'emitted-stop'),
                                (b'import:', b'exception:', 'emitted-stop'),
                                (b'import:', b'tag:', 'emitted-stop')]:
            with self.subTest(new=new):
                self.check_blocked(ROWS.replace(old, new), {0x200: EXACT}, REQUEST, cause)

    def test_unsupported_transfers_never_fall_through(self):
        for head, cause in [(b'CALL\tcall\t', 'indirect-call'),
                            (b'JZ\tbranch\t', 'indirect-branch'),
                            (b'JZ\tbranch\tunknown', 'invalid-target'),
                            (b'INT3\tnative\t', 'unknown-form-or-tag'),
                            (b'MOV\tcustom\t', 'unknown-form-or-tag'),
                            (b'RET\tret\t', 'unmatched-return')]:
            with self.subTest(head=head):
                rows = ROWS.replace(b'CALL\tcall\t0x200', head, 1)
                result = frontier(sparse_sites(rows), {}, {}, root=0x100)
                self.assertEqual([(s['va'], s['cause']) for s in result['unresolved']], [('0x100', cause)])

    def test_displaced_return_and_budget_are_distinct(self):
        lookup = sparse_sites(ROWS)
        strict = frontier(lookup, {0x200: EXACT}, REQUEST, root=0x100, displaced={0x206})
        self.assertEqual([(s['va'], s['cause']) for s in strict['unresolved']],
                         [('0x206', 'relocated-return-slot')])
        limited = frontier(lookup, {0x200: EXACT}, REQUEST, root=0x100, max_states=1)
        self.assertTrue(limited['truncated'])
        self.assertEqual(limited['cut_edges'], {'states': 1})
        self.assertEqual(limited['unresolved'], [])


if __name__ == '__main__':
    unittest.main()
