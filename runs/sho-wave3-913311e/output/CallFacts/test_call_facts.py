"""Synthetic controls: hand-made byte strings, no game bytes. Nothing is executed."""
import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import call_facts as cf
from capstone import CS_ARCH_X86, CS_MODE_32, Cs

BASE, SLOT, SLOT2 = 0x1000, 0x9000, 0x9004
LOAD = bytes.fromhex('8b3500900000')      # mov esi,[9000]
LOAD2 = bytes.fromhex('8b3504900000')     # mov esi,[9004]
CALL = b'\xff\xd6'                        # call esi


class Bytes:
    def __init__(self, data):
        self.data = data + b'\xcc' * 8

    def at(self, va, n):
        return self.data[va - BASE:va - BASE + n]


def run(code, site, taken=(), incoming=(), slots=(SLOT, SLOT2), kill=(), funcs=()):
    md = Cs(CS_ARCH_X86, CS_MODE_32)
    md.detail = True
    state, why = cf.register_facts(Bytes(code), md, [(BASE, BASE + len(code) - 1)], BASE, {BASE + site},
                                   set(incoming), set(taken), set(slots), set(funcs), set(kill))
    return why if state is None else state.get(BASE + site, {}).get('esi')


class Flow(unittest.TestCase):
    def test_straight_line(self):
        self.assertEqual(run(LOAD + CALL + b'\xc3', 6), ('iat', SLOT, False))

    def test_second_call_is_conditional(self):
        self.assertEqual(run(LOAD + CALL + CALL + b'\xc3', 8), ('iat', SLOT, True))

    def test_volatile_register_dies_at_call(self):
        # mov eax,[9000]; call eax; mov esi,eax; call esi
        self.assertIsNone(run(bytes.fromhex('a100900000ffd08bf0ffd6c3'), 9))

    def test_copy_and_code_constant(self):
        self.assertEqual(run(bytes.fromhex('a1009000008bf0ffd6c3'), 7), ('iat', SLOT, False))
        self.assertEqual(run(bytes.fromhex('be00200000ffd6c3'), 5, funcs=[0x2000]), ('code', 0x2000, False))

    def test_overwrites_kill(self):
        for name, hx in {'pop': '5e', 'partial': '66be0100', 'xchg': '87f0', 'cmov': '0f44f0', 'add': '83c601',
                         'popad': '61', 'other-load': '8b3508900000', 'fs-load': '648b3500900000',
                         'indexed-load': '8b34b500900000'}.items():
            with self.subTest(name):
                self.assertIsNone(run(LOAD + bytes.fromhex(hx) + CALL + b'\xc3', 6 + len(hx) // 2))

    def test_joins(self):
        # je +8; load A; jmp +6; load B; call esi
        agree = b'\x74\x08' + LOAD + b'\xeb\x06' + LOAD + CALL + b'\xc3'
        differ = b'\x74\x08' + LOAD + b'\xeb\x06' + LOAD2 + CALL + b'\xc3'
        missing = b'\x74\x06' + LOAD + CALL + b'\xc3'
        self.assertEqual(run(agree, 16), ('iat', SLOT, False))
        self.assertIsNone(run(differ, 16))
        self.assertIsNone(run(missing, 8))

    def test_loop_backedge(self):
        # load; L: call esi; jne L       the back edge adds a crossed call
        self.assertEqual(run(LOAD + CALL + b'\x75\xfc\xc3', 6), ('iat', SLOT, True))
        # load; L: call esi; pop esi; jne L
        self.assertIsNone(run(LOAD + CALL + b'\x5e\x75\xfb\xc3', 6))

    def test_unseen_entries_reset(self):
        for kw in ({'taken': [BASE + 6]}, {'incoming': [BASE + 6]}):
            self.assertIsNone(run(LOAD + CALL + b'\xc3', 6, **kw))

    def test_restoring_helper_resets(self):
        code = LOAD + bytes.fromhex('e8f50f0000') + CALL + b'\xc3'      # call 2000
        self.assertEqual(run(code, 11), ('iat', SLOT, True))
        self.assertIsNone(run(code, 11, kill=[0x2000]))

    def test_rejects(self):
        self.assertEqual(run(b'\xff\xe0' + LOAD + CALL + b'\xc3', 8), 'unmodeled-indirect-branch')
        self.assertEqual(run(LOAD + CALL + b'\xc3', 5), 'site-not-on-decoded-boundary')
        self.assertEqual(run(LOAD + b'\xff', 0), 'body-decode-mismatch')


class Chase(unittest.TestCase):
    def test_paths(self):
        code = (b'\xe9\x03\x00\x00\x00' + b'\xcc' * 3        # 1000 -> 1008
                + b'\xff\x25\x00\x90\x00\x00' + b'\xcc' * 2  # 1008 -> [9000]
                + b'\xff\x25\x00\xa0\x00\x00' + b'\xcc' * 2  # 1010 -> non-IAT slot
                + b'\xc3' + b'\xcc' * 7                      # 1018 plain
                + b'\xeb\xfe')                               # 1020 self loop
        pe, text = Bytes(code), (BASE, BASE + len(code))
        go = lambda va: cf.chase(pe, va, {SLOT}, {BASE: 'thunk'}, text)
        self.assertEqual(go(0x1000), (None, SLOT, ['w0-jmp-rel', 'raw-jmp-mem']))
        self.assertEqual(go(0x1010), (None, None, ['raw-jmp-mem']))
        self.assertEqual(go(0x1018), (0x1018, None, []))
        with self.assertRaises(cf.InputError):
            go(0x1020)


if __name__ == '__main__':
    unittest.main()
