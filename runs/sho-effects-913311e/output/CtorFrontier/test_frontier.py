"""Synthetic hostile ledgers for frontier.py. No client bytes are used."""
import hashlib
import importlib.util
import json
import struct
import tempfile
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location('frontier', Path(__file__).with_name('frontier.py'))
F = importlib.util.module_from_spec(spec)
spec.loader.exec_module(F)


def ledger(text):
    """Lines are 'va owner FORM kind [target] [reason]', one byte per site; '-' marks an empty field."""
    rows, entries = [], set()
    for line in text.strip().splitlines():
        va, owner, form, kind, *rest = line.split()
        target, why = (rest + ['-', '-'])[:2]
        rows.append([hex(int(va, 16)), '1', '1', '' if owner == '-' else hex(int(owner, 16)), form, kind,
                     '' if target == '-' else hex(int(target, 16)), '' if why == '-' else why])
        if owner != '-':
            entries.add(int(owner, 16))
    return F.Ledger(rows, entries)


def run(text, root=0x10, thunks=None):
    model = F.Classifier(ledger(text), [root], thunks)
    return model, model.classify(root)


class Paths(unittest.TestCase):
    def test_closed(self):
        _, r = run('10 10 MOV native\n11 10 RET ret')
        self.assertEqual((r['label'], r['site'], r['stops']), ('closed', None, {}))

    def test_execution_order_beats_address_order(self):
        # The lower-address stop is executed last.
        model, r = run('''10 10 JMP branch 13
11 10 DIV stop - instruction:LATE
12 10 RET ret
13 10 MOV stop - instruction:EARLY
14 10 JMP branch 11''')
        self.assertEqual((r['label'], r['site']), ('blocked-certain', 0x13))
        self.assertEqual(r['required'], {0x13, 0x11})

    def test_nested_first_with_path(self):
        _, r = run('''10 10 CALL call 20
11 10 DIV stop - instruction:DIV
12 10 RET ret
20 20 CALL call 30
21 20 RET ret
30 30 MUL stop - instruction:MUL
31 30 RET ret''')
        self.assertEqual((r['label'], r['path'], r['site']), ('blocked-certain', (0x10, 0x20), 0x30))
        self.assertEqual(r['required'], {0x30, 0x11})

    def test_optional_stop_does_not_block(self):
        model, r = run('''10 10 JZ branch 12
11 10 DIV stop - instruction:DIV
12 10 RET ret''')
        self.assertEqual((r['label'], r['stops'], r['required']), ('open-path', {0x11: 'optional'}, frozenset()))

    def test_optional_before_required(self):
        _, r = run('''10 10 JZ branch 12
11 10 DIV stop - instruction:DIV
12 10 MUL stop - instruction:MUL
13 10 RET ret''')
        self.assertEqual((r['label'], r['site'], r['optional'], r['never']), ('blocked-after-optional', 0x12, 1, 0))

    def test_split_is_not_reported_as_one_required_effect(self):
        model, r = run('''10 10 CALL call 20
11 10 RET ret
20 20 JZ branch 23
21 20 DIV stop - instruction:DIV
22 20 RET ret
23 20 MUL stop - instruction:MUL
24 20 RET ret''')
        self.assertEqual((r['label'], r['path'], r['site'], r['required']),
                         ('blocked-alternatives', (0x10,), None, frozenset()))
        self.assertEqual(model.what_if({'instruction:DIV'}), 1)
        self.assertEqual(len(model.witnesses()[0x10]), 1)

    def test_error_path_is_separate_and_not_required(self):
        _, r = run('''10 10 JZ branch 12
11 10 CALL stop - import:MSVCR80.dll!_CxxThrowException
12 10 MUL stop - instruction:MUL
13 10 RET ret''')
        self.assertEqual((r['label'], r['site'], r['optional'], r['never']), ('blocked-unless-error', 0x12, 0, 1))

    def test_throw_through_wrapper_never_returns(self):
        # The bytes after the call to the wrapper are not an original continuation.
        _, r = run('''10 10 JZ branch 12
11 10 CALL call 20
12 10 RET ret
20 20 CALL stop - import-noreturn:X.dll!die
21 20 RET ret''')
        self.assertEqual((r['label'], r['stops']), ('open-path', {0x20: 'never-return'}))
        _, r = run('10 10 CALL stop - import:MSVCR80.dll!abort\n11 10 RET ret')
        self.assertEqual((r['label'], r['stops']), ('never-returns', {0x10: 'never-return'}))

    def test_thunk_name_gives_noreturn(self):
        text = '10 10 CALL stop 20 call-thunk\n11 10 RET ret\n20 20 JMP stop - indirect-or-local-branch'
        self.assertEqual(run(text, thunks={0x20: 'A.dll!exit'})[1]['label'], 'never-returns')
        model, r = run(text, thunks={0x20: 'A.dll!strlen'})
        self.assertEqual((r['label'], model.effect_at[0x10]), ('blocked-certain', 'import:A.dll!strlen'))
        self.assertEqual(run(text)[0].effect_at[0x10], 'call-thunk')

    def test_unstopped_call_to_thunk_is_never_clean(self):
        # CtorProof's challenge: the call row alone must not hide the import JMP.
        text = '10 10 CALL call 20\n11 10 RET ret\n20 20 JMP stop - indirect-or-local-branch'
        for thunks in (None, {0x20: 'A.dll!strlen'}):
            _, r = run(text, thunks=thunks)
            self.assertEqual((r['label'], r['path'], r['site']), ('blocked-certain', (0x10,), 0x20))
        self.assertEqual(run(text, thunks={0x20: 'A.dll!exit'})[1]['label'], 'never-returns')

    def test_recursion_and_loops_do_not_prove_return(self):
        self.assertEqual(run('10 10 CALL call 10\n11 10 RET ret')[1]['label'], 'never-returns')
        self.assertEqual(run('10 10 JMP branch 10\n11 10 RET ret')[1]['label'], 'never-returns')
        _, r = run('10 10 JZ branch 12\n11 10 CALL call 10\n12 10 RET ret')
        self.assertEqual(r['label'], 'closed')

    def test_dispatch_holes_block(self):
        for text, why in (('10 10 MOV native', 'dispatch:unlisted'),
                          ('10 10 MOV native\n11 - RET ret', 'dispatch:orphan'),
                          ('10 10 MOV native\n11 11 RET ret', 'dispatch:cross-owner')):
            model, r = run(text)
            self.assertEqual((r['label'], model.effect_at[r['site']]), ('blocked-certain', why))

    def test_unknown_jump_makes_later_effect_not_required(self):
        # A computed jump may leave directly, so only the jump itself is claimed on its arm.
        _, r = run('''10 10 JZ branch 12
11 10 JMP stop - indirect-or-local-branch
12 10 MUL stop - instruction:MUL
13 10 RET ret''')
        self.assertEqual(r['label'], 'blocked-alternatives')

    def test_tail_call_and_callee_policy(self):
        _, r = run('10 10 JMP branch 20\n20 20 DIV stop - instruction:DIV\n21 20 RET ret')
        self.assertEqual((r['path'], r['site']), ((0x10,), 0x20))
        _, r = run('10 10 CALL stop 20 offline:denied\n11 10 RET ret\n20 20 RET ret')
        self.assertEqual((r['label'], r['site']), ('blocked-certain', 0x10))

    def test_effect_only_behind_blocked_call_is_not_a_candidate(self):
        _, r = run('''10 10 CALL call 20
11 10 JZ branch 13
12 10 DIV stop - instruction:DIV
13 10 RET ret
20 20 MUL stop - instruction:MUL
21 20 RET ret''')
        self.assertEqual((r['label'], set(r['stops'])), ('blocked-certain', {0x20}))

    def test_joint_families(self):
        model, r = run('10 10 MUL stop - instruction:MUL\n11 10 DIV stop - instruction:DIV\n12 10 RET ret')
        self.assertEqual([model.what_if(s) for s in ({'instruction:MUL'}, {'instruction:DIV'},
                                                     {'instruction:MUL', 'instruction:DIV'})], [0, 0, 1])
        self.assertEqual(model.witnesses()[0x10], {'instruction:MUL', 'instruction:DIV'})


class Rejects(unittest.TestCase):
    def bad(self, text, root=0x10):
        with self.assertRaises(F.Bad):
            run(text, root)

    def test_malformed(self):
        self.bad('10 10 MOV magic\n11 10 RET ret')                 # new kind must be reviewed
        self.bad('10 10 MOV stop\n11 10 RET ret')                  # stop without reason
        self.bad('10 10 MOV native - hidden\n11 10 RET ret')       # native carrying a reason
        self.bad('11 11 RET ret\n10 10 RET ret')                   # unordered
        self.bad('10 10 CALL call 99\n11 10 RET ret')              # unowned callee
        self.bad('10 10 RET ret', root=0x11)
        with self.assertRaises(F.Bad):
            F.Classifier(ledger('10 10 RET ret'), [0x10, 0x10])

    def test_receipt_binding(self):
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            sites = ('\t'.join(F.HEADER) + '\n0x10\t1\t1\t0x10\tRET\tret\t\t\n').encode()
            names = b'entry_va\tname\n00000010\tx\n'
            (d / 'sites.tsv').write_bytes(sites)
            (d / 'functions.tsv').write_bytes(names)
            files = {'sites.tsv': hashlib.sha256(sites).hexdigest(), 'functions.tsv': hashlib.sha256(names).hexdigest()}
            (d / 'generated.json').write_text(json.dumps({'files': files}))
            self.assertEqual(F.load(d)[2], files['sites.tsv'])
            with self.assertRaises(F.Bad):
                F.load(d, '0' * 64)
            (d / 'sites.tsv').write_bytes(sites.replace(b'ret\t', b'native\t'))
            with self.assertRaises(F.Bad):
                F.load(d)

    def test_byte_contradiction(self):
        class Fake:
            def __init__(self, data):
                self.data = data

            def read(self, va, size):
                return self.data[va - 0x10:va - 0x10 + size]
        model = F.Classifier(ledger('10 10 MOV native\n11 10 RET ret'), [0x10])
        self.assertEqual(F.check_bytes(Fake(b'\x90\xc3'), model, {}), 2)
        for data in (b'\xc3\xc3', b'\x90\x90'):
            with self.assertRaises(F.Bad):
                F.check_bytes(Fake(data), model, {})
        with self.assertRaises(F.Bad):
            F.Pe(b'MZ' + bytes(100))


class Bytes(unittest.TestCase):
    def test_transfers(self):
        self.assertEqual(F.encoded(b'\xe8' + struct.pack('<i', -5), 0x100), ('call', 0x100))
        self.assertEqual(F.encoded(b'\x0f\x84\x01\0\0\0', 0x100), ('jcc', 0x107))
        self.assertEqual(F.encoded(b'\xf3\xc3', 0x100), ('ret', None))
        self.assertEqual(F.encoded(b'\xff\xd6', 0x100), ('call', None))
        self.assertEqual(F.encoded(b'\xff\x35\0\0\0\0', 0x100), ('plain', None))

    def test_absolute_operands(self):
        a = struct.pack('<I', 0x1234)
        for raw, want in ((b'\xa1' + a, (True, False)), (b'\xa3' + a, (False, True)), (b'\x0b\x05' + a, (True, False)),
                          (b'\x09\x05' + a, (True, True)), (b'\xc7\x05' + a + a, (False, True)),
                          (b'\xd9\x1d' + a, (False, True)), (b'\xd9\x05' + a, (True, False)),
                          (b'\xf3\x0f\x11\x05' + a, (False, True)), (b'\x39\x05' + a, (True, False))):
            self.assertEqual(F.absolute(raw), (0x1234, *want), raw.hex())
        for raw in (b'\x68' + a, b'\x64\xa1' + a, b'\x8b\x45\x05', b'\x05' + a):
            self.assertIsNone(F.absolute(raw), raw.hex())


if __name__ == '__main__':
    unittest.main()
