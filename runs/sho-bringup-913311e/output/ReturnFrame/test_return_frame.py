"""Synthetic P-Code controls. Constants here are invented and no client data is read."""
import copy
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import return_frame as rf

EAX, ECX, EBX, ESP, EBP, ESI, EDI, FS = 0, 4, 12, 16, 20, 24, 28, 0x110
HANDLER, KEY = 0x5000, 0x9000
RAM = ['space', 'ram', 0]


def reg(n):
    return ['register', n, 4]


def tmp(n):
    return ['unique', n, 4]


def num(n):
    return ['const', n % rf.MOD, 4]


def at(base, disp):
    return ['INT_ADD', tmp(8), [reg(base), num(disp)]]


def push(source):
    """source: ('r', register), ('c', constant) or ('m', base, displacement)"""
    if source[0] == 'm':
        ops = [at(*source[1:]), ['LOAD', tmp(16), [RAM, tmp(8)]]]
    else:
        ops = [['COPY', tmp(16), [reg(source[1]) if source[0] == 'r' else num(source[1])]]]
    return 'PUSH', ops + [['INT_SUB', reg(ESP), [reg(ESP), num(4)]], ['STORE', None, [RAM, reg(ESP), tmp(16)]]]


def pop(register):
    return 'POP', [['LOAD', tmp(16), [RAM, reg(ESP)]], ['INT_ADD', reg(ESP), [reg(ESP), num(4)]],
                   ['COPY', reg(register), [tmp(16)]]]


def load(register, base, disp):
    return 'MOV', [at(base, disp), ['LOAD', tmp(16), [RAM, tmp(8)]], ['COPY', reg(register), [tmp(16)]]]


def store(base, disp, value):
    return 'MOV', [at(base, disp), ['COPY', tmp(16), [value]], ['STORE', None, [RAM, tmp(8), tmp(16)]]]


def lea(register, base, disp):
    return 'LEA', [at(base, disp), ['COPY', reg(register), [tmp(8)]]]


def move(register, value):
    return 'MOV', [['COPY', reg(register), [value]]]


def flag():
    return ['INT_EQUAL', ['register', 0x206, 1], [reg(ESP), num(0)]]


def ret(cleanup=0):
    ops = [['LOAD', reg(rf.RETURN_PC), [RAM, reg(ESP)]], ['INT_ADD', reg(ESP), [reg(ESP), num(4)]]]
    if cleanup:
        ops.append(['INT_ADD', reg(ESP), [reg(ESP), num(cleanup)]])
    return 'RET', ops + [['RETURN', None, [reg(rf.RETURN_PC)]]]


def opener():
    return [
        push(('c', HANDLER)), push(('m', FS, 0)), load(EAX, ESP, 16), store(ESP, 16, reg(EBP)), lea(EBP, ESP, 16),
        ('SUB', [['INT_SUB', reg(ESP), [reg(ESP), reg(EAX)]], flag()]),
        push(('r', EBX)), push(('r', ESI)), push(('r', EDI)), move(EAX, ['ram', KEY, 4]),
        ('XOR', [at(EBP, -4), ['LOAD', tmp(16), [RAM, tmp(8)]], ['INT_XOR', tmp(16), [tmp(16), reg(EAX)]],
                 ['STORE', None, [RAM, tmp(8), tmp(16)]]]),
        ('XOR', [['INT_XOR', reg(EAX), [reg(EAX), reg(EBP)]]]), push(('r', EAX)), store(EBP, -24, reg(ESP)),
        push(('m', EBP, -8)), load(EAX, EBP, -4), store(EBP, -4, num(-2)), store(EBP, -8, reg(EAX)),
        lea(EAX, EBP, -16), store(FS, 0, reg(EAX)), ret(),
    ]


def closer():
    return [load(ECX, EBP, -16), store(FS, 0, reg(ECX)), pop(ECX), pop(EDI), pop(EDI), pop(ESI), pop(EBX),
            move(ESP, reg(EBP)), pop(EBP), push(('r', ECX)), ret()]


def rows(body):
    return [(0x100 + i, 1, form, copy.deepcopy(ops)) for i, (form, ops) in enumerate(body)]


def classify(body):
    return rf.match(rf.summarize(rows(body))[0])[0]


class ReturnFrameTests(unittest.TestCase):
    def test_supported_pair(self):
        summary, body = rf.summarize(rows(opener()))
        self.assertEqual(rf.match(summary), ('seh4-frame-open', {'handler': hex(HANDLER), 'key': hex(KEY)}))
        self.assertEqual(rf.frame_size_domain(body, rf.SIZE)[0], 8)
        self.assertEqual(classify(closer()), 'seh4-frame-close')

    def test_every_missing_instruction_is_refused(self):
        for make in (opener, closer):
            for index in range(len(make())):
                body = make()
                del body[index]
                with self.subTest(make=make.__name__, index=index):
                    try:
                        self.assertIsNone(classify(body))
                    except rf.Refuse:
                        pass

    def test_near_misses(self):
        swapped = closer()
        swapped[5], swapped[6] = swapped[6], swapped[5]
        wrong_link = opener()
        wrong_link[14] = push(('m', EBP, -4))
        live_old_slot = opener()
        live_old_slot[17] = store(EBP, -8, reg(EBX))
        extra_effect = opener()
        extra_effect.insert(20, move(ECX, num(1)))
        for body in (swapped, wrong_link, live_old_slot, extra_effect):
            self.assertIsNone(classify(body))

    def test_ordinary_return_keeps_its_slot(self):
        summary, _ = rf.summarize(rows([push(('r', EBX)), pop(EBX), ret()]))
        self.assertEqual((summary['return_slot'], summary['return_word']), ('ESP', 'mem(ESP)'))
        self.assertIsNone(rf.match(summary)[0])

    def test_explicit_refusals(self):
        cases = {
            'return-shape': [ret(4)],
            'no-return': [push(('r', EBX))],
            'instruction-after-return': [ret(), ret()],
            'instruction:CBRANCH': [('JC', [['CBRANCH', ['unique', 0, 1], [num(0)]]]), ret()],
            'partial-overlap': [store(ESP, -4, reg(EAX)), load(ECX, ESP, -2), ret()],
            'partial-register': [('MOV', [['COPY', ['register', EAX, 1], [['const', 1, 1]]]]), ret()],
            'undefined-temporary': [move(EAX, tmp(64)), ret()],
        }
        for reason, body in cases.items():
            with self.subTest(reason=reason), self.assertRaises(rf.Refuse) as caught:
                rf.summarize(rows(body))
            if reason != 'partial-register':
                self.assertEqual(str(caught.exception), reason)

    def test_symbolic_alias_is_an_obligation(self):
        _, body = rf.summarize(rows([store(ESP, -8, num(1)), load(ECX, EBP, 0), ret()]))
        self.assertIn(['EBP', 'ESP-8'], rf.frame_size_domain(body, rf.SIZE)[1])


if __name__ == '__main__':
    unittest.main()
