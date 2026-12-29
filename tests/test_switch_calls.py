"""Invented switch records only. No instruction, table index or branch is executed."""
from hashlib import sha256
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import switch_calls as calls


BASE = 0x10000000
OWNER, PC, NEAR = BASE+0x1100, BASE+0x1145, BASE+0x1169
A, B, C = BASE+0x113e, BASE+0x117c, BASE+0x1180
TABLE = BASE+0x1200
SHORT_LINE = (b'0x10001145\t0x10001100\t0x10001140\t0x10001143\t0x1000113e\t0x14\t0x10001200\t'
              b'0x1000113e,0x1000117c,0x1000113e\n')
NEAR_LINE = (b'0x10001169\t0x10001100\t0x10001160\t0x10001163\t0x10001180\t0x1c\t0x10001220\t'
             b'0x1000117c,0x10001180\n')


class Layout:
    def __init__(self):
        self.rows = {OWNER: {'thunk': '0'}}
        self.thunks = set()
        self.owners = dict.fromkeys(range(OWNER, OWNER+0xa0), OWNER)

    def owner(self, pc):
        return self.owners.get(pc, 0)


def row(pc=PC, reg=20, table=TABLE):
    return [pc, 7, 'JMP', [
        ['INT_MULT', ['unique', 27904, 4], [['register', reg, 4], ['const', 4, 4]]],
        ['INT_ADD', ['unique', 28416, 4], [['const', table, 4], ['unique', 27904, 4]]],
        ['LOAD', ['unique', 94720, 4], [['space', 'ram', 0], ['unique', 28416, 4]]],
        ['BRANCHIND', None, [['unique', 94720, 4]]]]]


class SwitchCalls(unittest.TestCase):
    def setUp(self):
        for attr in ('BASE', 'TEXT', 'RECORDS', 'IMAGE'):
            self.addCleanup(setattr, calls, attr, getattr(calls, attr))
        calls.BASE, calls.TEXT = BASE, (OWNER, OWNER+0x200)
        calls.RECORDS = {
            PC: calls.Record(OWNER, PC-5, A, 20, TABLE, (A, B, A), 'a'*64),
            NEAR: calls.Record(OWNER, NEAR-9, C, 28, TABLE+32, (B, C), 'b'*64),
        }
        self.grants = {PC: (OWNER, 20, (A, B, A)), NEAR: (OWNER, 28, (B, C))}
        self.layout = Layout()
        self.image = bytearray(0x1300)
        self.image[0x1140:0x114c] = bytes.fromhex('83fd02 77f9 ff24ad00120010')
        self.image[0x1160:0x1170] = bytes.fromhex('83ff01 0f8717000000 ff24bd20120010')
        self.image[0x1200:0x120c] = bytes.fromhex('3e110010 7c110010 3e110010')
        self.image[0x1220:0x1228] = bytes.fromhex('7c110010 80110010')
        calls.IMAGE = sha256(self.image).hexdigest()

    def recognize(self, record, owner=OWNER, widths=b'\x04'):
        return calls.match(self.grants, record, owner, self.image, self.layout, widths)

    def test_short_backward_default_and_repeated_ordinals(self):
        self.assertEqual(self.recognize(row()),
                         'return table_branch<0x1000113e,0x1000117c,0x1000113e>(m,0x10001145,0x10001100,0x14);')

    def test_near_forward_default_and_register_offset(self):
        self.assertEqual(self.recognize(row(NEAR, 28, TABLE+32)),
                         'return table_branch<0x1000117c,0x10001180>(m,0x10001169,0x10001100,0x1c);')

    def test_wrong_owner_or_approval_cannot_borrow_case(self):
        self.assertIsNone(self.recognize(row(), owner=OWNER+1))
        for grant in ((OWNER, 20, (A, A, B)), (OWNER, 20, (A, B)), (OWNER, 20.0, (A, B, A)),
                      (OWNER, 20, [A, B, A]), (OWNER+1, 20, (A, B, A)), self.grants[NEAR]):
            self.grants[PC] = grant
            self.assertIsNone(self.recognize(row()))
        del self.grants[PC]
        self.assertIsNone(self.recognize(row()))

    def test_literal_typed_graph_and_single_selector_byte(self):
        for widths in (b'', b'\x08', b'\x04\x04'):
            self.assertIsNone(self.recognize(row(), widths=widths))
        for path, value in [((0,), PC+1), ((1,), 7.0), ((2,), 'CALL'),
                            ((3,0,2,0,1), 16), ((3,0,2,1,1), 8), ((3,0,1,1), 0),
                            ((3,1,2,0,1), TABLE+4), ((3,1,2,1,2), 8),
                            ((3,2,2,0,1), 'register'), ((3,2,2,0,2), False),
                            ((3,2,2,1,1), 27904), ((3,3,0), 'CALLIND'), ((3,3,2,0,2), 1)]:
            with self.subTest(path=path):
                edited = node = row()
                for key in path[:-1]:
                    node = node[key]
                node[path[-1]] = value
                self.assertIsNone(self.recognize(edited))
        extra = row()
        extra[3].append(extra[3][-1])
        self.assertIsNone(self.recognize(extra))

    def test_all_guard_and_table_bytes_are_bound(self):
        for i in (*range(0x1140, 0x114c), *range(0x1200, 0x120c)):
            self.image[i] ^= 1
            self.assertIsNone(self.recognize(row()), hex(i))
            self.image[i] ^= 1

    def test_partial_table_ownership_or_foreign_destinations(self):
        for pc in (PC-4, PC-1, PC+6, A, B, TABLE+11):
            self.layout.owners[pc] = OWNER+0x200
            self.assertIsNone(self.recognize(row()), hex(pc))
            self.layout = Layout()
        self.layout.thunks.add(OWNER)
        self.assertIsNone(self.recognize(row()))

    def test_grant_selection_requires_exact_nonempty_sorted_rows(self):
        def selected(body):
            data = calls.HEADER + body
            return calls._selected(data, sha256(data).hexdigest())
        self.assertEqual(selected(NEAR_LINE), [NEAR])
        self.assertEqual(selected(SHORT_LINE+NEAR_LINE), [PC, NEAR])
        for body in (b'', SHORT_LINE*2, NEAR_LINE+SHORT_LINE, NEAR_LINE[:-1],
                     SHORT_LINE.replace(b'\n', b'\r\n'), SHORT_LINE.replace(b'0x14', b'0x014'),
                     SHORT_LINE.replace(b'0x1000117c', b'0x1000117d')):
            with self.assertRaises(ValueError):
                selected(body)
        with self.assertRaises(ValueError):
            calls._selected(calls.HEADER+SHORT_LINE, sha256(calls.HEADER+NEAR_LINE).hexdigest())

    def test_policy_and_import_overlap_rejected_before_window_read(self):
        raw = calls.HEADER+NEAR_LINE
        for pc in (OWNER, NEAR-8, NEAR-1, NEAR+6, B, C, TABLE+39):
            for imports, denied in (({}, {pc}), ({pc: 'example!entry'}, set())):
                with self.assertRaisesRegex(ValueError, 'policy'):
                    calls.collect(None, self.image, self.layout, imports, denied, raw, sha256(raw).hexdigest())


if __name__ == '__main__':
    unittest.main()
