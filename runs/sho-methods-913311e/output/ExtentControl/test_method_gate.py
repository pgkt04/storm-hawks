"""Synthetic metadata tables only; no client bytes or instructions."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import method_gate as mg

A, B, T, G, N, H = 0x401000, 0x402000, 0x403000, 0x404000, 0x405000, 0x406000
OLD = {
    A: (5, 3, A, 'CALL', 'stop', G, 'offline:gate'),        # checkpointed site, callee G
    A + 5: (5, 1, A, 'JMP', 'stop', N, 'out-of-body-branch'),
    B: (1, 3, B, 'RET', 'ret', 0, ''),
    T: (6, 1, T, 'JMP', 'stop', 0, 'indirect-or-local-branch'),
    G: (1, 3, G, 'RET', 'ret', 0, ''),
    N: (5, 3, 0, 'CALL', 'stop', B, 'call-unowned-resume'),
    N + 5: (5, 3, 0, 'CALL', 'stop', T, 'call-thunk'),
    N + 10: (2, 4, 0, 'CALL', 'stop', 0, 'not-near-direct-call'),
    N + 12: (6, 4, 0, 'CALL', 'stop', 0, 'import:M.dll!f'),
    N + 18: (5, 3, 0, 'CALL', 'stop', G, 'call-unowned-resume'),
    N + 23: (1, 3, 0, 'RET', 'ret', 0, ''),
    H: (1, 1, 0, 'NOP', 'native', 0, ''),
}
BEFORE = {va: ('f', va == T, '') for va in (A, B, T, G)}


def row(old, **change):
    names = 'size', 'ops', 'owner', 'form', 'kind', 'target', 'reason'
    return tuple(change.get(n, v) for n, v in zip(names, old))


def candidate():
    new = dict(OLD)
    for va in OLD:
        if N <= va < H:
            new[va] = row(OLD[va], owner=N)
    new[N] = row(new[N], kind='call', reason='')
    new[N + 18] = row(new[N + 18], kind='call', reason='')
    new[A + 5] = row(new[A + 5], kind='branch', reason='')
    return new


def run(new, *, roots=(N,), fresh=(N,), grants=None, transfers=None, lowered=(), handler=None, denied=(A,)):
    functions = {**BEFORE, **{va: ('m', False, '') for va in fresh}}
    gate = mg.Gate(OLD, new, functions, BEFORE, set(roots), set(denied), handler or {H: {'catch'}},
                   grants or {}, transfers or {}, set(lowered))
    gate.ownership()
    gate.rows()
    gate.exposed = gate.reach()
    return gate, {(rule, va) for rule, va, _ in gate.findings}


BASE = {('incoming-transfer', hex(A + 5)), ('checkpoint-bypass', hex(N + 18))}


class GateTest(unittest.TestCase):
    def test_identity_is_clean(self):
        self.assertEqual(run(OLD, roots=(), fresh=())[1], set())

    def test_automatic_edges_are_reported(self):
        gate, found = run(candidate())
        self.assertEqual(found, BASE)
        self.assertEqual(gate.exposed, {N})

    def test_exact_transfer_review(self):
        good = {A + 5: (A, N, 'branch')}
        self.assertEqual(run(candidate(), transfers=good)[1], BASE - {('incoming-transfer', hex(A + 5))})
        self.assertEqual(run(candidate(), transfers={A + 5: (A, N, 'call')})[1], BASE)
        self.assertIn(('unused-transfer', hex(B)), run(candidate(), transfers={B: (B, N, 'call')})[1])

    def test_mutations(self):
        cases = {
            'indirect': (N + 10, dict(kind='call', reason=''), 'indirect-permission'),
            'service': (N + 12, dict(kind='service', reason=''), 'service-expansion'),
            'checkpoint': (A, dict(kind='call', reason=''), 'checkpoint'),
            'thunk call': (N + 5, dict(kind='call', reason=''), 'transfer-rule'),
            'relabelled stop': (N + 12, dict(reason='other'), 'transfer-rule'),
            'target': (N, dict(target=G), 'instruction-changed'),
            'stolen row': (B, dict(owner=N), 'owner-changed'),
            'handler swallowed': (H, dict(owner=N), 'handler-owner'),
        }
        for name, (va, change, rule) in cases.items():
            with self.subTest(name):
                new = candidate()
                new[va] = row(new[va], **change)
                self.assertIn((rule, hex(va)), run(new)[1])

    def test_grant_is_bound_to_import_and_site(self):
        new = candidate()
        new[N + 12] = row(new[N + 12], kind='service', reason='')
        self.assertEqual(run(new, grants={N + 12: ('s', 'M.dll!f')})[1], BASE)
        self.assertIn(('service-binding', hex(N + 12)), run(new, grants={N + 12: ('s', 'M.dll!g')})[1])
        self.assertIn(('unused-grant', hex(N + 12)), run(candidate(), grants={N + 12: ('s', 'M.dll!f')})[1])

    def test_roots(self):
        self.assertIn(('unlisted-root', hex(N)), run(candidate(), roots=())[1])
        self.assertEqual(run(candidate(), roots=(N, H))[1], BASE)  # a skipped proposal is not a hazard
        self.assertIn(('existing-root', hex(B)), run(candidate(), roots=(N, B))[1])
        self.assertIn(('handler-root', hex(N)), run(candidate(), handler={N: {'unwind'}})[1])
        self.assertIn(('handler-transfer', hex(A + 5)), run(candidate(), handler={N: {'unwind'}})[1])

    def test_candidate_only_rows_are_refused(self):
        for owner in (0, N, B):
            for kind, reason in (('native', ''), ('stop', 'instruction:NOP')):
                with self.subTest(owner=owner, kind=kind):
                    new = candidate()
                    new[N + 24] = (5, 1, owner, 'NOP', kind, 0, reason)
                    self.assertIn(('candidate-only-row', hex(N + 24)), run(new)[1])

    def test_lost_row_and_stale_transfer(self):
        new = candidate()
        del new[B]
        new[N] = row(new[N], kind='stop', reason='call-unowned-resume')
        found = run(new)[1]
        self.assertIn(('lost-row', hex(B)), found)
        self.assertIn(('transfer-rule', hex(N)), found)

    def test_lowering_must_be_declared(self):
        old = dict(OLD)
        try:
            OLD[H] = (1, 1, 0, 'ADC', 'stop', 0, 'instruction:ADC')
            new = dict(OLD)
            new[H] = row(OLD[H], kind='native', reason='')
            self.assertEqual(run(new, roots=(), fresh=())[1], {('transfer-rule', hex(H))})
            self.assertEqual(run(new, roots=(), fresh=(), lowered=['ADC'])[1], set())
        finally:
            OLD.clear()
            OLD.update(old)

    def test_rows_match_reviewed_map(self):
        def check(last, new):
            functions = {va: ('f', va == T, '', '', f'{va:x}-{end:x}') for va, end in
                         ((A, A + 9), (B, B), (T, T + 5), (G, G), (N, last))}
            gate = mg.Gate(OLD, new, functions, BEFORE, {N}, {A}, {}, {}, {}, set())
            gate.owner_map()
            return {(rule, va) for rule, va, _ in gate.findings}
        self.assertEqual(check(N + 23, candidate()), set())
        stray = candidate()
        stray[H] = row(stray[H], owner=N)
        self.assertIn(('owner-map', hex(H)), check(N + 23, stray))
        self.assertIn(('owner-map', hex(N + 23)), check(N + 22, candidate()))
        short = candidate()
        short[N + 23] = OLD[N + 23]
        self.assertEqual(check(N + 22, short), set())  # ends on a call whose resume rule applies
        short[N + 18] = row(short[N + 18], kind='native', reason='')
        self.assertEqual(check(N + 22, short), {('open-body', hex(N + 18))})

    def test_program_tables(self):
        gate, _ = run(OLD, roots=(), fresh=())
        blocks = [(A, A + 10, A, A), (B, B + 1, B, B), (T, T + 6, T, T), (G, G + 1, G, G), (N, N + 24, 0, N), (H, H + 1, 0, H)]
        gate.program((A, blocks, {}), (A, blocks, {}))
        self.assertEqual(gate.findings, [])
        gate.program((A, blocks, {}), (B, blocks[:-1], {(N, B, N + 5): ''}))
        self.assertEqual({r for r, *_ in gate.findings}, {'program-entry', 'edge-table', 'block-table'})


if __name__ == '__main__':
    unittest.main()
