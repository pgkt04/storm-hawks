"""Synthetic tests for cut_audit.Audit.trial and cleanup. No game bytes."""
import importlib.util
import struct
import unittest
from pathlib import Path

spec = importlib.util.spec_from_file_location('cut_audit', Path(__file__).with_name('cut_audit.py'))
cut = importlib.util.module_from_spec(spec)
spec.loader.exec_module(cut)
LO = 0x1000


class Fake:
    def __init__(self, text, imports=None):
        self.lo, self.text, self.hi = LO, bytes(text), LO + len(text)
        self._imports = imports or {}

    def imports(self):
        return self._imports


def audit(text, w0, catches=(), imports=None):
    return cut.Audit(Fake(text, imports), {e: ('f', r) for e, r in w0.items()}, set(catches), set())


class Trial(unittest.TestCase):
    # Entry LO owns 5 bytes; continuation starts at LO+5.
    HEAD = b'\x90' * 5

    def run_trial(self, tail, extra=None, catches=(), imports=None):
        a = audit(self.HEAD + tail, {LO: [(LO, LO + 5)], **(extra or {})}, catches, imports)
        code, exits, issues = a.trial(LO, LO + 5)
        return sum(i.size for i in code.values()), dict(exits), issues

    def test_return_leaves_following_code_out(self):
        self.assertEqual(self.run_trial(b'\x83\xc4\x04\xc3\x90\xc3'), (4, {'ret': 1}, set()))

    def test_stops_before_catch_entry(self):
        got = self.run_trial(b'\x83\xc4\x04\x6a\x00\xc3', catches=[LO + 8])
        self.assertEqual(got, (3, {}, {'enters_eh_funclet'}))

    def test_instruction_covering_catch_entry(self):
        self.assertIn('spans_eh_entry', self.run_trial(b'\x83\xc4\x04\xc3', catches=[LO + 6])[2])

    def test_fall_into_other_entry(self):
        got = self.run_trial(b'\x90\xc3', extra={LO + 6: [(LO + 6, LO + 7)]})
        self.assertEqual(got, (1, {}, {'foreign_body'}))

    def test_jump_to_other_entry_and_its_middle(self):
        other = {LO + 7: [(LO + 7, LO + 9)]}
        self.assertEqual(self.run_trial(b'\xeb\x00\x90\xc3', extra=other)[1:], ({'tail_jump': 1}, set()))
        self.assertEqual(self.run_trial(b'\xeb\x01\x90\xc3', extra=other)[2], {'foreign_body'})

    def test_own_body_must_be_instruction_start(self):
        ranges = {LO: [(LO, LO + 5), (LO + 7, LO + 9)]}
        for disp, bad in ((0, set()), (1, {'own_body_mid_instruction'})):
            a = audit(self.HEAD + bytes((0xeb, disp)) + b'\x31\xc0', ranges)
            self.assertEqual(a.trial(LO, LO + 5)[2], bad)

    def test_indirect_jump_int3_and_end(self):
        self.assertEqual(self.run_trial(b'\xff\xe0')[2], {'indirect_jump'})
        self.assertEqual(self.run_trial(b'\x90\xcc')[2], {'int3'})
        self.assertEqual(self.run_trial(b'\x90')[2], {'outside_text'})

    def test_both_sides_of_conditional_checked(self):
        self.assertEqual(self.run_trial(b'\x74\x01\xc3\xcc')[2], {'int3'})

    def test_overlapping_decode(self):
        self.assertIn('overlapping_decode', self.run_trial(b'\x74\x01\xb8\xc3\x90\x90\x90\xc3')[2])

    def test_noreturn_import_stops_and_returning_one_does_not(self):
        call = b'\xff\x15' + struct.pack('<I', 0x9000) + b'\xcc'
        self.assertEqual(self.run_trial(call, imports={0x9000: ('c', 'exit')}),
                         (6, {'noreturn_call': 1}, set()))
        self.assertEqual(self.run_trial(call, imports={0x9000: ('c', 'free')})[2], {'int3'})

    def test_cleanup(self):
        for tail, want in ((b'\x83\xc4\x04\xc3', 'add_esp_first'), (b'\x59\xc3', 'pop_first'),
                           (b'\x90\x83\xc4\x04', 'add_esp_later'), (b'\xc3', 'none_seen'),
                           (b'\xe8\0\0\0\0\x83\xc4\x08', 'add_esp_after_next_call')):
            self.assertEqual(cut.cleanup(audit(self.HEAD + tail, {LO: [(LO, LO + 5)]}), LO + 5), want)


if __name__ == '__main__':
    unittest.main()
