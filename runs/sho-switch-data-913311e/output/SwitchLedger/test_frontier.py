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


class SwitchFixture:
    """Independent invented byte map, sites and table (never run)."""
    base = 0x71a00000

    def __init__(self, near=False, reg=8, cases=(0x30, 0x40, 0x30), default=0x20):
        base = self.base
        self.pc = 9 if near else 5
        self.entries = [base]
        self.nonthunks = {base}
        self.fields = [hex(base + self.pc), hex(base), hex(base), hex(base + 3), hex(base + default),
                       hex(reg), hex(base + 0x80), ','.join(hex(base + dest) for dest in cases)]
        length = max(256, 0x80 + 4 * len(cases))
        self.raw = bytearray(length)
        self.pe = F.Pe.__new__(F.Pe)  # Only synthetic tests bypass the real-file digest gate.
        self.pe.raw = self.raw
        self.pe.parts = [(length, base - F.BASE, length, 0)]
        self.pe.text = [(base, base + length)]
        self.rows = {}
        self.site(0, bytes((0x83, 0xf8 | reg // 4, len(cases) - 1)), 'CMP', 'native')
        rel = default - self.pc
        self.site(3, b'\x0f\x87' + struct.pack('<i', rel) if near else b'\x77' + struct.pack('<b', rel),
                  'JA', 'branch', hex(base + default))
        self.site(self.pc, bytes((0xff, 0x24, 0x85 | (reg // 4 << 3))) + struct.pack('<I', base + 0x80),
                  'JMP', 'switch')
        self.site(self.pc + 7, b'\xc3', 'RET', 'ret')  # A fallthrough/EXIT bug would make the root return.
        for dest in (0x20, 0x30, 0x40):
            self.site(dest, b'\xcc', 'INT3', 'stop', reason='instruction:INT3')
        for i, dest in enumerate(cases):
            struct.pack_into('<I', self.raw, 0x80 + 4 * i, base + dest)

    def site(self, offset, raw, form, kind, target='', reason=''):
        self.raw[offset:offset + len(raw)] = raw
        ops = {'CMP': '10', 'JA': '3', 'JMP': '4'}.get(form, '1')
        self.rows[offset] = [hex(self.base + offset), str(len(raw)), ops, hex(self.base), form, kind, target, reason]

    def sidecar(self):
        return (F.SWITCH_HEADER + '\n' + '\t'.join(self.fields) + '\n').encode('ascii')

    def sites(self):
        return [self.rows[k] for k in sorted(self.rows)]

    def ledger(self):
        return F.Ledger(self.sites(), self.entries, switches=F.switch_rows(self.sidecar()),
                        nonthunks=self.nonthunks, pe=self.pe)

    def files(self):
        return {'switches.tsv': self.sidecar(), 'functions.tsv': f'entry_va\tthunk\n{self.base:x}\t0\n'.encode(),
                'sites.tsv': ''.join('\t'.join(r) + '\n' for r in [F.HEADER, *self.sites()]).encode()}


class Switches(unittest.TestCase):
    def test_all_arcs_no_fallthrough_no_exit(self):
        for near in (False, True):
            for reg in (0, 4, 8, 12, 20, 24, 28):
                with self.subTest(near=near, reg=reg):
                    f = SwitchFixture(near, reg)
                    base = f.base
                    model = F.Classifier(f.ledger(), [base])
                    r = model.classify(base)
                    self.assertEqual(model.node(base + f.pc).next, (base + 0x30, base + 0x40, base + 0x30))
                    self.assertEqual((r['label'], set(r['stops'])), ('never-returns', {base + n for n in (0x20, 0x30, 0x40)}))
                    self.assertNotIn(base + f.pc + 7, model.bodies[base].nodes)
                    self.assertEqual(F.check_bytes(f.pe, model, {}), 6)

    def test_positive_signed_imm8_controls_table_extent(self):
        for count in (2, 128):
            f = SwitchFixture(cases=(0x30,) * count)
            self.assertEqual(f.ledger().switches[f.base + f.pc], (f.base + 0x30,) * count)
        for count in (1, 129):
            f = SwitchFixture(cases=(0x30,) * count)
            with self.assertRaises(F.Bad):
                f.ledger()

    def test_real_return_on_one_arm_does_not_hide_other_stops(self):
        f = SwitchFixture()
        f.site(0x30, b'\xc3', 'RET', 'ret')
        r = F.Classifier(f.ledger(), [f.base]).classify(f.base)
        self.assertEqual((r['label'], set(r['stops'])), ('open-path', {f.base + 0x20, f.base + 0x40}))

    def test_default_can_still_be_a_stopped_jump_into_an_adjacent_table(self):
        f = SwitchFixture()
        end = 0x80 + 3 * 4
        f.site(0x20, b'\xff\x24\x95' + struct.pack('<I', f.base + end), 'JMP', 'stop', reason='indirect-or-local-branch')
        f.site(0x50, b'\xc3', 'RET', 'ret')
        struct.pack_into('<I', f.raw, end, f.base + 0x50)
        model = F.Classifier(f.ledger(), [f.base])
        result = model.classify(f.base)
        self.assertEqual((result['site'], model.node(f.base + 0x20).stop), (f.base + 0x20, 'indirect-or-local-branch'))
        self.assertNotIn(f.base, model.clean)
        self.assertNotIn(f.base + 0x50, model.bodies[f.base].nodes)

    def test_no_invented_default_or_case_start(self):
        for field in ('cases', 'default'):
            for dest in (0x31, 1, 0, 3, 5, 0x80, 0x70):  # interior, guard, table, or absent
                with self.subTest(field=field, dest=dest), self.assertRaises(F.Bad):
                    SwitchFixture(**{field: (0x30, dest) if field == 'cases' else dest}).ledger()
        for owner in ('', '0x71a00040'):
            f = SwitchFixture()
            f.rows[0x40][3] = owner
            if owner:
                f.entries.append(int(owner, 16))
            with self.assertRaises(F.Bad):
                f.ledger()

    def test_unguarded_edge_is_rejected_even_in_an_unreached_owner(self):
        for offset in (3, 5):
            f = SwitchFixture()
            f.site(0x70, b'\xeb' + struct.pack('<b', offset - 0x72), 'JMP', 'branch', hex(f.base + offset))
            other = f.base + 0x70
            f.rows[0x70][3] = hex(other)
            f.entries.append(other)
            with self.assertRaisesRegex(F.Bad, 'alternate edge'):
                f.ledger()

    def test_guard_table_and_return_bytes(self):
        for offset, value in ((0, 0x81), (1, 0xf8), (2, 1), (3, 0x76), (4, 0),
                              (5, 0x90), (6, 0x25), (7, 0x85), (8, 0x90), (0x84, 0x30)):
            f = SwitchFixture()
            f.raw[offset] = value
            with self.subTest(offset=offset), self.assertRaises(F.Bad):
                f.ledger()
        for raw in (b'\x90', b'\xcf', b'\xc3\x90', b'\xc2'):
            f = SwitchFixture()
            f.site(0x30, raw, 'RET', 'ret')
            with self.subTest(raw=raw), self.assertRaises(F.Bad):
                f.ledger()
        f = SwitchFixture()
        f.site(0x7f, b'\x90\x90', 'NOP', 'native')
        with self.assertRaisesRegex(F.Bad, 'overlaps'):
            f.ledger()
        f = SwitchFixture()
        f.pe.text = [(f.base, f.base + 0x88)]  # last word would be virtual-only/out of section
        with self.assertRaisesRegex(F.Bad, 'immutable text'):
            f.ledger()

    def test_guard_and_ledger_identity(self):
        for offset, col, replacement in ((0, 1, '2'), (0, 2, '9'), (0, 4, 'TEST'), (3, 1, '1'), (3, 4, 'JBE'),
                                         (3, 6, '0x071a00020'), (5, 2, '04'), (5, 3, '0x071a00000'),
                                         (3, 6, '0x71a00030'), (5, 1, '6'), (5, 3, ''), (5, 4, 'CALL'),
                                         (5, 5, 'native'), (5, 6, '0x71a00040'), (5, 7, 'retained-stop')):
            f = SwitchFixture()
            f.rows[offset][col] = replacement
            with self.subTest(offset=offset, col=col, value=replacement), self.assertRaises(F.Bad):
                f.ledger()
        f = SwitchFixture()
        with self.assertRaises(F.Bad):
            F.Ledger(f.sites(), f.entries)
        f.nonthunks.clear()
        with self.assertRaises(F.Bad):
            f.ledger()

    def test_strict_sidecar(self):
        f = SwitchFixture()
        data = f.sidecar()
        header, row = data.split(b'\n', maxsplit=1)
        for bad in (header + b'\n', data[:-1], data + b'\n', data.replace(b'\n', b'\r\n'), data.replace(b'pc\t', b'PC\t'),
                    data + row, data + row.replace(b'0x71a00005', b'0x71a00004'),
                    data.replace(b'\t0x8\t', b'\t0x08\t'), data.replace(b'\t0x8\t', b'\t0x10\t'),
                    data.replace(b'0x71a00080', b'0x71a00081'), data.replace(b'0x71a', b'0x71A'),
                    data.replace(b'0x71a00030,0x71a00040,0x71a00030', b'0x71a00030'),
                    data.replace(b'\t0x71a00000\t', b'\t0x0\t', 1), data.replace(b'0x71a00040', b'0x171a00040'),
                    data.replace(b',', b', '), header + b'\n' + row[:-1] + b'\textra\n'):
            with self.subTest(bad=bad), self.assertRaises(F.Bad):
                F.switch_rows(bad)

    def test_sidecar_requires_exact_three_way_binding(self):
        f = SwitchFixture()
        with tempfile.TemporaryDirectory() as d:
            d = Path(d)
            data = f.files()
            receipt = {k: hashlib.sha256(v).hexdigest() for k, v in data.items()}
            for k, v in data.items():
                (d / k).write_bytes(v)
            path = d / 'generated.json'
            pin = receipt['switches.tsv']
            sites_pin = receipt['sites.tsv']
            path.write_text('{"files":{},"files":' + json.dumps(receipt) + '}')
            with self.assertRaisesRegex(F.Bad, 'ambiguous generation receipt'):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            path.write_text(json.dumps({'files': receipt}))
            with self.assertRaisesRegex(F.Bad, '--sites-sha'):
                F.load(d, switches_sha=pin, pe=f.pe)
            parsed, _, _ = F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            self.assertEqual(parsed.switches[f.base + f.pc], tuple(f.base + n for n in (0x30, 0x40, 0x30)))
            for bad in (None, '0' * 64):
                with self.assertRaises(F.Bad):
                    F.load(d, sites_pin, switches_sha=bad, pe=f.pe)
            with self.assertRaises(F.Bad):
                F.load(d, sites_pin, switches_sha=pin)  # no image for byte validation
            changed = data['sites.tsv'].replace(b'instruction:INT3', b'instruction:OTHER')
            (d / 'sites.tsv').write_bytes(changed)
            path.write_text(json.dumps({'files': {**receipt, 'sites.tsv': hashlib.sha256(changed).hexdigest()}}))
            with self.assertRaisesRegex(F.Bad, 'sites.tsv digest'):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            (d / 'sites.tsv').write_bytes(data['sites.tsv'])
            path.write_text(json.dumps({'files': receipt}))
            side = d / 'switches.tsv'
            side.write_bytes(data['switches.tsv'].replace(b'0x8\t', b'0xc\t'))
            with self.assertRaisesRegex(F.Bad, 'digest'):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            side.write_bytes(data['switches.tsv'])
            names = d / 'functions.tsv'
            for bad in (data['functions.tsv'].replace(b'\t0\n', b'\t1\n'), data['functions.tsv'] + b'71a00000\t0\n'):
                names.write_bytes(bad)
                path.write_text(json.dumps({'files': {**receipt, 'functions.tsv': hashlib.sha256(bad).hexdigest()}}))
                with self.assertRaisesRegex(F.Bad, 'nonthunk'):
                    F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            names.write_bytes(data['functions.tsv'])
            receipt['switches.tsv'] = 'f' * 64
            path.write_text(json.dumps({'files': receipt}))
            with self.assertRaises(F.Bad):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            del receipt['switches.tsv']
            path.write_text(json.dumps({'files': receipt}))
            with self.assertRaises(F.Bad):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            (d / 'switches.tsv').unlink()
            with self.assertRaises(F.Bad):
                F.load(d, sites_pin, switches_sha=pin, pe=f.pe)
            with self.assertRaises(F.Bad):
                F.load(d, pe=f.pe)  # a switch kind is not self-authenticating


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
