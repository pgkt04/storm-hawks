"""Negative controls for ldiv_calls. Every row is synthetic; pinned files are only read if SHO_REPO is set.

python -I -B test_ldiv_calls.py REPO [--pinned]
"""
import copy
import csv
import sys
import unittest
from pathlib import Path

REPO = Path(sys.argv.pop(1)).resolve() if len(sys.argv) > 1 else Path.cwd()
PINNED = '--pinned' in sys.argv and not sys.argv.remove('--pinned')
HERE = Path(__file__).resolve().parent
sys.path[:0] = [str(HERE), str(REPO / 'tools/lift/whole')]
import ldiv_calls as calls
from import_flow import Owner, Refuse

RAM = ['const', 417, 8]
ESP, FOUR = ['register', 16, 4], ['const', 4, 4]
BASE, HELPER = 0x500000, 0x502000
SLOTS = {calls.SLOT: calls.IMPORT}


def reg(n):
    return ['register', n, 4]


class Asm:
    def __init__(self, base=BASE):
        self.base, self.pc, self.rows, self.code = base, base, [], {}

    def add(self, raw, form, ops):
        raw = bytes.fromhex(raw) if isinstance(raw, str) else raw
        self.rows.append([self.pc, len(raw), form, ops])
        self.code[self.pc] = raw
        self.pc += len(raw)
        return self.rows[-1][0]

    def step(self, item):
        raw, form, ir = item
        return self.add(raw, form, ir(self.pc, RAM))

    def push(self, n):
        return self.step(calls._push(bytes((0x50 + n // 4,)), 267520, reg(n)))

    def call(self, target, size=5):
        disp = (target - self.pc - 5 & 0xffffffff).to_bytes(4, 'little')
        return self.add(b'\xe8' + disp, 'CALL', [
            ['INT_SUB', ESP, [ESP, FOUR]], ['STORE', None, [RAM, ESP, ['const', self.pc + 5, 4]]],
            ['CALL', None, [['ram', target, 4]]]])

    def ret(self, raw='c3', pop=4):
        return self.add(raw, 'RET', [['LOAD', ['unique', 9, 4], [RAM, ESP]], ['INT_ADD', ESP, [ESP, ['const', pop, 4]]],
                                     ['RETURN', None, [['unique', 9, 4]]]])

    def owner(self, roots=(), slots=None):
        return Owner(self.base, copy.deepcopy(self.rows), dict(self.code), RAM, roots, slots or SLOTS)


def program(form='settled', steps=None, tail=None, pushes=4):
    """(Asm, call pc, window PCs). A NOP keeps the window away from the owner entry."""
    asm = Asm()
    asm.add('90', 'NOP', [])
    if form == 'carried':
        for n in (8, 4, 8, 0)[:pushes]:
            asm.push(n)
        asm.call(HELPER)
    window = [asm.step(s) for s in (steps or calls.FORMS[form][2])]
    if tail:
        tail(asm)
    asm.ret()
    return asm, window[2], window


def helper(raw='c3', pops=2, entry=(), branch=False):
    asm = Asm(HELPER)
    asm.push(24)
    asm.push(28)
    for n in (28, 24)[:pops]:
        asm.step(calls._pop(n))
    asm.ret(raw)
    body = asm.owner(entry)
    return lambda va: body if va == HELPER else (_ for _ in ()).throw(Refuse('callee-unowned'))


def replaced(form, index, item):
    steps = list(calls.FORMS[form][2])
    steps[index] = item
    return steps


class Matching(unittest.TestCase):
    def refuse(self, why, form='settled', roots=(), slots=None, callee=None, **build):
        asm, pc, _ = program(form, **build)
        with self.assertRaises(Refuse) as caught:
            calls.match(asm.owner(roots, slots), pc, callee or helper())
        self.assertIn(why, str(caught.exception))

    def test_accepts_both_forms_and_reports_registers(self):
        for form, source, owed in (('settled', 'ECX', 8), ('carried', 'EAX', 24)):
            asm, pc, window = program(form)
            site = calls.match(asm.owner(), pc, helper())
            self.assertEqual((site.form, site.numerator, site.cleanup_bytes, site.resume, site.start),
                             (form, source, owed, pc + 6, window[0]))
            # The first readers are the two scale instructions, whichever order they have.
            self.assertEqual({site.first_edx_read, site.first_eax_read}, set(window[3:5]))
            self.assertEqual(asm.code[site.first_edx_read][:2], b'\x69\xd2')
            self.assertEqual(asm.code[site.first_eax_read][:2], b'\x69\xc0')
            self.assertEqual(bool(site.owed_call), form == 'carried')

    def test_every_byte_bit_is_significant(self):
        for form in calls.FORMS:
            asm, pc, window = program(form)
            for at in window:
                for bit in range(8 * len(asm.code[at])):
                    owner = asm.owner()
                    raw = bytearray(owner.code[at])
                    raw[bit // 8] ^= 1 << bit % 8
                    owner.code[at] = bytes(raw)
                    with self.assertRaises(Refuse):
                        calls.match(owner, pc, helper())

    def test_every_ir_leaf_is_significant(self):
        def leaves(node, path=()):
            if isinstance(node, list):
                for i, child in enumerate(node):
                    yield from leaves(child, path + (i,))
            else:
                yield path
        for form in calls.FORMS:
            asm, pc, window = program(form)
            clean = asm.owner()
            for at in window:
                for path in leaves(clean.rows[at][3]):
                    # Mutate after graph construction so this tests the template, not Owner's own checks.
                    owner = asm.owner()
                    node = owner.rows[at][3]
                    for i in path[:-1]:
                        node = node[i]
                    node[path[-1]] = 'CHANGED' if not isinstance(node[path[-1]], int) else node[path[-1]] + 1
                    with self.assertRaises(Refuse):
                        calls.match(owner, pc, helper())
                owner = asm.owner()
                owner.rows[at][3].append(['COPY', reg(8), [reg(0)]])
                with self.assertRaises(Refuse):
                    calls.match(owner, pc, helper())

    def test_hidden_result_shape(self):
        # push denominator, numerator, &temporary; call; add esp,12; read through EAX.
        asm = Asm()
        asm.add('90', 'NOP', [])
        asm.step(calls._DENOMINATOR)
        asm.push(4)
        asm.push(0)
        pc = asm.step(calls._CALL)
        asm.step(calls._add(b'\x83\xc4\x0c', 16, 12))
        asm.add('8b10', 'MOV', [['LOAD', ['unique', 7, 4], [RAM, reg(0)]], ['COPY', reg(8), [['unique', 7, 4]]]])
        asm.ret()
        with self.assertRaises(Refuse):
            calls.match(asm.owner(), pc, helper())
        self.refuse('window-bytes:settled:5', steps=replaced('settled', 5, calls._add(b'\x83\xc4\x0c', 16, 12)))

    def test_exchanged_halves_and_other_divisors(self):
        swapped = replaced('settled', 3, calls._scale(b'\x69\xd2' + calls.R.to_bytes(4, 'little'), 8, calls.R))
        swapped[4] = calls._scale(b'\x69\xc0' + calls.A.to_bytes(4, 'little'), 0, calls.A)
        self.refuse('window-bytes', steps=swapped)
        for value in (0, 0xffffffff, calls.Q + 1):
            self.refuse('window-bytes:settled:0', steps=replaced('settled', 0, calls._push(
                b'\x68' + value.to_bytes(4, 'little'), 544512, ['const', value, 4])))

    def test_pushed_operands_have_one_way_in(self):
        for form in calls.FORMS:
            asm, pc, window = program(form)
            for at in window[1:3]:
                with self.assertRaisesRegex(Refuse, 'window-entry'):
                    calls.match(asm.owner([at]), pc, helper())
            # Entry after the call cannot change what this call returns to; it is still reported.
            late = asm.owner([window[4]])
            self.assertEqual(calls.late_entries(late, calls.match(late, pc, helper())), [window[4]])

    def test_interior_branch_into_arguments(self):
        asm, pc, window = program(tail=lambda a: a.add('ebfe', 'JMP', [['BRANCH', None, [['ram', BASE + 6, 4]]]]))
        self.assertEqual(window[1], BASE + 6)
        with self.assertRaisesRegex(Refuse, 'window-entry:settled:1'):
            calls.match(asm.owner(), pc, helper())

    def test_import_binding(self):
        for name in ('MSVCR80.dll!div', 'MSVCR80.dll!_ldiv', 'MSVCR80D.dll!ldiv', 'OTHER.dll!ldiv'):
            self.refuse('import-binding', slots={calls.SLOT: name})
        self.refuse('import-binding', slots={calls.SLOT + 4: calls.IMPORT})
        asm, pc, _ = program()
        for at in (pc + 6, pc + 1, BASE):
            with self.assertRaisesRegex(Refuse, 'not-ldiv-call'):
                calls.match(asm.owner(), at)

    def test_caller_saved_ecx(self):
        copy_ecx = lambda a: a.add('8bc1', 'MOV', [['COPY', reg(0), [reg(4)]]])
        self.refuse('volatile-read', tail=copy_ecx)
        self.refuse('volatile-escape', tail=lambda a: a.call(HELPER))
        self.refuse('volatile-partial', tail=lambda a: a.add('b100', 'MOV', [
            ['COPY', ['register', 4, 1], [['const', 0, 1]]]]))
        self.refuse('volatile-escape', tail=lambda a: a.add('e900000000', 'JMP', [
            ['BRANCH', None, [['ram', 0x600000, 4]]]]))

        def replaced_first(a):
            a.add('8bce', 'MOV', [['COPY', reg(4), [reg(24)]]])
            copy_ecx(a)
        asm, pc, window = program(tail=replaced_first)
        self.assertEqual(calls.match(asm.owner(), pc).ecx_closed, (window[-1] + 6,))

    def test_shared_cleanup_needs_the_earlier_call(self):
        self.refuse('window-bytes:settled:5', steps=replaced('settled', 5, calls._add(b'\x83\xc4\x18', 16, 24)))
        self.refuse('argument', form='carried', pushes=3)
        self.refuse('callee-return', form='carried', callee=helper('c21000'))
        self.refuse('callee-return', form='carried', callee=helper(pops=1))
        self.refuse('callee-entry', form='carried', callee=helper(entry=[HELPER + 1]))
        asm, pc, _ = program('carried')
        with self.assertRaisesRegex(Refuse, 'owed-callee'):
            calls.match(asm.owner(), pc)

    def test_published_generator_identity(self):
        # Schrage's decomposition fixes which half is which, independent of any client data.
        self.assertEqual(calls.A * calls.Q + calls.R, calls.M)
        for seed in (1, 2, calls.Q - 1, calls.Q, calls.Q + 2, 123456789, calls.M - 1):
            quotient, remainder = divmod(seed, calls.Q)
            mixed = calls.A * remainder - calls.R * quotient
            self.assertEqual(mixed + (calls.M if mixed < 0 else 0), calls.A * seed % calls.M)
            exchanged = calls.A * quotient - calls.R * remainder
            self.assertNotEqual(exchanged % calls.M, calls.A * seed % calls.M)


class Service(unittest.TestCase):
    def test_only_the_listed_caller_and_exact_row(self):
        asm, pc, _ = program()
        row = next(r for r in asm.rows if r[0] == pc)
        self.assertEqual(calls.service(row, BASE, {pc: BASE}, RAM), 'long_divide')
        self.assertIsNone(calls.service(row, BASE, {}, RAM))
        self.assertIsNone(calls.service(row, BASE + 1, {pc: BASE}, RAM))
        for i, value in ((1, 5), (2, 'JMP'), (3, row[3][:-1])):
            changed = [*row[:i], value, *row[i + 1:]]
            with self.assertRaisesRegex(Refuse, 'ldiv-site-ir'):
                calls.service(changed, BASE, {pc: BASE}, RAM)
        with self.assertRaisesRegex(Refuse, 'ldiv-site-ir'):
            calls.service(row, BASE, {pc: BASE}, ['const', 418, 8])


@unittest.skipUnless(PINNED, 'pinned evidence not requested')
class Pinned(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        sys.path[:0] = [str(REPO / p) for p in ('tools', 'tools/offline', 'tools/lift/integer')]
        import generate
        cls.image = (REPO / 'Storm Hawks Sky Race/dev/game/sho.exe').read_bytes()
        cls.imports = generate.import_names(cls.image)
        cls.raw = (HERE / 'sites.tsv').read_bytes()
        cls.layouts = [generate.Layout(csv.DictReader(
            (REPO / run / 'export/functions.tsv').read_text('utf-8').splitlines(), delimiter='\t'))
            for run in ('runs/sho-init-913311e', 'runs/sho-methods-913311e')]

    def test_w12_and_w13_agree(self):
        first, second = (calls.approved(self.raw, self.image, layout, self.imports) for layout in self.layouts)
        self.assertEqual(len(first), 167)
        self.assertEqual(first, second)

    def test_table_image_import_and_owner_changes(self):
        args = self.raw, self.image, self.layouts[0], self.imports
        with self.assertRaisesRegex(Refuse, 'unreviewed-ldiv-sites'):
            calls.approved(self.raw.replace(b'qualified', b'Qualified', 1), *args[1:])
        broken = bytearray(self.image)
        broken[0x437bb6 - 0x400000] ^= 1
        with self.assertRaisesRegex(Refuse, 'ldiv-site-bytes'):
            calls.approved(self.raw, bytes(broken), *args[2:])
        with self.assertRaisesRegex(Refuse, 'import-binding'):
            calls.approved(*args[:3], {**self.imports, calls.SLOT: 'MSVCR80.dll!div'})

        class Moved:
            rows, thunks = self.layouts[0].rows, self.layouts[0].thunks

            def owner(_, va):
                return 0 if va == 0x437bc9 else self.layouts[0].owner(va)
        with self.assertRaisesRegex(Refuse, 'ldiv-site-owner'):
            calls.approved(self.raw, self.image, Moved(), self.imports)


if __name__ == '__main__':
    unittest.main()
