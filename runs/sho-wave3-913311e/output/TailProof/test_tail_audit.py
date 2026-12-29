"""Hand-made x86 byte controls for tail_audit. No game bytes."""
import struct
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import tail_audit as t

LO, FREE = 0x1000, 0x1800   # FREE is the audited callee


def rel(op, at, to):
    return bytes([op]) + struct.pack('<i', to - at - 5)


class Tail(unittest.TestCase):
    def program(self, parts, owners, **kw):
        text = bytearray(b'\xcc' * 0x1000)
        for va, code in parts.items():
            text[va - LO:va - LO + len(code)] = code
        return t.Program(bytes(text), LO, {FREE: [(FREE, FREE + 6)], **owners}, FREE, **kw)

    def one(self, prog, lo, hi, entry=LO, **kw):
        return t.audit(prog, [{'entry': entry, 'lo': lo, 'hi': hi, 'verdict': 'x', 'decoded': 0}], **kw)[0]

    def test_nested_call_stops_one_site_only(self):
        p = self.program({0x1005: b'\x90' + rel(0xe8, 0x1006, FREE) + b'\x83\xc4\x08\xc3'}, {LO: [(LO, 0x1005)]})
        r = self.one(p, 0x1005, 0x100f)
        self.assertEqual((r['single'], r['linear'], r['joint_insns'], r['closed'], r['leftover']), (2, 2, 4, True, []))
        self.assertEqual(r['cleanup'], 'shared_add_esp')

    def test_code_after_ret_is_leftover(self):
        p = self.program({0x1005: b'\x90\xc3\x90\xc3'}, {LO: [(LO, 0x1005)]})
        self.assertEqual(self.one(p, 0x1005, 0x1009)['leftover'], [(0x1007, 0x1009)])

    def test_terminal_call_has_no_fallthrough(self):
        p = self.program({0x1005: rel(0xe8, 0x1005, 0x1900) + b'\xc3'}, {LO: [(LO, 0x1005)], 0x1900: [(0x1900, 0x1906)]},
                         terminal={0x1900})
        r = self.one(p, 0x1005, 0x100b)
        self.assertEqual((r['joint_insns'], r['leftover']), (1, [(0x100a, 0x100b)]))

    def test_tail_jump_to_callee_has_no_fallthrough(self):
        p = self.program({0x1005: rel(0xe9, 0x1005, FREE) + b'\xc3'}, {LO: [(LO, 0x1005)]})
        r = self.one(p, 0x1005, 0x100b)
        self.assertEqual([e[1] for e in r['edges']], ['tail_jump'])
        self.assertEqual(r['leftover'], [(0x100a, 0x100b)])

    def test_int3_padding_byte_as_operand(self):
        p = self.program({0x1005: b'\x33\xcc\xc3'}, {LO: [(LO, 0x1005)]})
        r = self.one(p, 0x1005, 0x1006)
        self.assertEqual((r['split_at'], r['flow_end']), ([0x1005], 0x1008))

    def test_shared_epilogue_needs_the_sibling_site(self):
        parts = {0x1005: b'\x90\xc3', 0x1015: b'\xeb\xee'}
        owner = {LO: [(LO, 0x1005), (0x1010, 0x1015)]}
        p = self.program(parts, owner)
        both = [{'entry': LO, 'lo': a, 'hi': a + 2, 'verdict': 'x', 'decoded': 0} for a in (0x1005, 0x1015)]
        r = t.audit(p, both)[1]
        self.assertEqual((r['closed'], r['borrowed']), (True, [(0x1015, 0x1005)]))
        # Without the sibling root this target lies in a hole of the record, still reported.
        self.assertEqual(self.one(p, 0x1015, 0x1017)['holes'], [(0x1015, 0x1005)])

    def test_refusals(self):
        other = {LO: [(LO, 0x1005)], 0x1100: [(0x1100, 0x1110)]}
        for code, why in ((b'\xff\xe0', 'indirect_jump'), (b'\xcc', 'int3'), (b'\x0f\xff', None),
                          (rel(0xe9, 0x1005, 0x1300), 'detached_unowned_target'),
                          (rel(0xe9, 0x1005, 0x1104), 'jmp_into_other_record_0x1100'),
                          (rel(0xe9, 0x1005, 0x1002), 'joins_owner_mid_instruction')):
            p = self.program({LO: b'\xb8\0\0\0\0', 0x1005: code, 0x1300: b'\xc3'}, other)
            r = self.one(p, 0x1005, 0x1005 + len(code))
            self.assertFalse(r['closed'], code)
            if why:
                self.assertIn(why, [w for _, w in r['refused']])

    def test_fallthrough_into_another_entry_is_refused(self):
        p = self.program({0x1005: b'\x90'}, {LO: [(LO, 0x1005)], 0x1006: [(0x1006, 0x1008)]})
        self.assertEqual(self.one(p, 0x1005, 0x1006)['refused'], [(0x1006, 'next_into_other_record_0x1006')])

    def test_fallthrough_into_unrecorded_funclet_is_not_absorbed(self):
        p = self.program({0x1005: b'\x90\x90\xc3'}, {LO: [(LO, 0x1005)]})
        r = self.one(p, 0x1005, 0x1008, catches={0x1006})
        self.assertEqual((r['refused'], r['leftover']), ([(0x1006, 'next_into_unrecorded_entry')], [(0x1006, 0x1008)]))

    def test_reason_needs_exact_count(self):
        row = {'verdict': 'incomplete_disassembly', 'linear': 5, 'decoded': 4, 'misaligned': [], 'split_at': [], 'leftover': []}
        self.assertEqual(t.reasons(row), ['unexplained'])
        self.assertEqual(t.reasons({**row, 'decoded': 5}), ['stopped_at_next_noreturn_call'])


if __name__ == '__main__':
    unittest.main()
