"""Synthetic byte-stream rejection tests. No image input or machine execution."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from startup_closure import decode, reachable_bytes, spans, walk


def parse(stream, used=None):
    buf = bytes.fromhex(stream)
    return walk(0, [(0,len(buf))], lambda pc,n: buf[pc:pc+n], {} if used is None else used)


class TestBounds(unittest.TestCase):
    def test_truncated_direct(self):
        with self.assertRaisesRegex(ValueError, 'truncated'):
            parse('e8 00 00 00')

    def test_unknown_boundary(self):
        with self.assertRaisesRegex(ValueError, 'unknown opcode'):
            parse('cc c3')

    def test_crossing_branch(self):
        with self.assertRaisesRegex(ValueError, 'crosses fence'):
            parse('eb 01 c3')

    def test_branch_targets_immediate(self):
        with self.assertRaisesRegex(ValueError, 'overlap'):
            parse('74 01 68 c3 00 00 00 c3')

    def test_collision_previous_body(self):
        with self.assertRaisesRegex(ValueError, 'overlap'):
            parse('68 01 02 03 04 c3', {3:'old'})

    def test_iat_jump_stops_before_unknown(self):
        body = parse('ff 25 24 10 00 00 cc')
        self.assertEqual([(i.edge,i.target,i.end) for i in body], [('iat_jump',0x1024,6)])

    def test_noreturn_still_rejoins_alternate(self):
        body = parse('74 08 e8 05 00 00 00 83 c4 14 5e c3')
        self.assertEqual(spans(reachable_bytes(body,{12})), [(0,7),(10,12)])
        self.assertEqual(spans(reachable_bytes(body,set())), [(0,12)])

    def test_backwards_loop_not_a_new_entry(self):
        body = parse('ff d0 72 fc c3')
        self.assertEqual([(i.edge, i.target) for i in body],
                         [('register_eax',None),('conditional',0),('return',None)])

    def test_signed_displacement(self):
        ins = decode(0x20, bytes.fromhex('e8 dB ff ff ff'))
        self.assertEqual((ins.edge,ins.target), ('direct',0))


if __name__ == '__main__':
    unittest.main()
