"""Negative controls for the static matcher. No image, guest or generated code is loaded."""
from copy import deepcopy
from hashlib import sha256
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools/lift/whole'))
import sync_calls as m


class SparseBytes:
    def __init__(self, entries):
        self.entries = dict(entries)

    def startswith(self, prefix, offset):
        return self.entries.get(offset) == prefix


class Owners:
    def __init__(self, bodies):
        self.rows, self.bytes, self.thunks = {}, {}, set()
        for b in bodies:
            lo, hi = b.owner, b.owner + len(b.raw)
            self.rows[lo] = {'thunk': '0', 'name': '_atexit' if b == m.REGISTER else 'synthetic',
                             'inclusive_ranges': f'{lo:08x}-{hi-1:08x}'}
            self.bytes.update((v, lo) for v in range(lo, hi))

    def owner(self, v):
        return self.bytes.get(v)


def call(pc, slot):
    esp, t = ['register', 16, 4], ['unique', 388864, 4]
    return [pc, 6, 'CALL', [['COPY', t, [['ram', slot, 4]]],
                            ['INT_SUB', esp, [esp, ['const', 4, 4]]],
                            ['STORE', None, [['space', 'ram', 0], esp, ['const', pc+6, 4]]],
                            ['CALLIND', None, [t]]]]


class SyncCalls(unittest.TestCase):
    def setUp(self):
        self.r = r = next(r for r in m.RULES if r.pc == 0x89725b)
        bodies = (r.root, r.exit, m.REGISTER)
        self.image = SparseBytes([(b.owner-m.BASE, b.raw) for b in bodies] +
                                 [(m.TABLE + 4*r.index-m.BASE, r.root.owner.to_bytes(4, 'little'))])
        self.layout = Owners(bodies)
        self.row = call(r.pc, r.slot)
        self.approval = {r.pc: (0x897250, 0x897266, 0xa67558, 'semaphore_create')}

    def match(self, row=None, approved=None, owner=0x897250, widths=b'\x08'):
        return m.match(self.approval if approved is None else approved, self.row if row is None else row,
                       owner, self.image, self.layout, widths)

    def test_exact_call_and_no_projection_widening(self):
        self.assertEqual(self.match(), 'semaphore_create')
        self.assertIsNone(self.match(approved={}))
        self.assertIsNone(self.match(approved={self.r.pc: (*self.r.key()[:3], 'mutex_create')}))
        self.assertIsNone(self.match(approved={self.r.pc: (0x897250, 0x897266, 0xa6755c, 'semaphore_create')}))
        for bad in (0x897250, 0x897261, 0x897266, 0x89726b, 0x8a1346, 0x45cbc3, 0x88e866):
            self.assertIsNone(self.match(call(bad, self.r.slot), {bad: self.r.key()}))
        self.assertIsNone(self.match(owner=0x897280))
        self.assertIsNone(self.match(widths=b'\x04'))

    def test_typed_selector_call_target_and_resume(self):
        for path, value in (((0,2,0,1), 0x8a40fc), ((0,2,0,2), 2), ((1,2,1,1), 16),
                            ((2,2,0,2), False), ((2,2,2,1), 0x897260), ((3,2,0), ['unique', 123, 4])):
            row = deepcopy(self.row)
            node = row[3]
            for i in path[:-1]:
                node = node[i]
            node[path[-1]] = value
            self.assertIsNone(self.match(row), (path, value))
        self.assertIsNone(self.match([self.r.pc, 6.0, *self.row[2:]]))
        self.assertIsNone(self.match([self.r.pc, 6, 'JMP', self.row[3]]))

    def test_full_frame_bytes_and_ownership(self):
        r = self.r
        for base, offset in ((r.root.owner, 3), (r.root.owner, 18), (r.root.owner, 22),
                             (r.root.owner, 32), (r.exit.owner, 1), (r.exit.owner, 8),
                             (m.REGISTER.owner, 3), (m.TABLE + 4*r.index, 0)):
            pos = base-m.BASE
            old = self.image.entries[pos]
            changed = bytearray(old)
            changed[offset] ^= 1
            self.image.entries[pos] = bytes(changed)
            self.assertIsNone(self.match(), (base, offset))
            self.image.entries[pos] = old
        self.layout.bytes[r.save+4] = r.exit.owner
        self.assertIsNone(self.match())

    def test_long_mutex_is_not_an_immediate_close(self):
        for pc in (0x89a356, 0x89a396):
            r = next(r for r in m.RULES if r.pc == pc)
            bodies = (r.root, r.exit, m.REGISTER)
            layout = Owners(bodies)
            thunk = 0x69501a
            layout.rows[thunk] = dict(name='operator_delete[]', thunk='1', inclusive_ranges='0069501a-0069501f')
            layout.thunks.add(thunk)
            layout.bytes.update((i,thunk) for i in range(thunk,thunk+6))
            image = SparseBytes([(b.owner-m.BASE,b.raw) for b in bodies] +
                                [(thunk-m.BASE,bytes.fromhex('ff2558468a00')),
                                 (m.TABLE+4*r.index-m.BASE,r.root.owner.to_bytes(4,'little'))])
            row, selected = call(r.pc,0x8a40fc), {r.pc:r.key()}
            def check(): return m.match(selected,row,r.root.owner,image,layout,b'\x08')
            self.assertEqual(check(),'mutex_create')
            for offset in (1,8,19,20,31,38,39,46):
                # Head load, zero arm, stopped delete, head write, backedge,
                # ESI cleanup and held close must retain the exact graph.
                old = r.exit.raw
                changed = bytearray(old)
                changed[offset] ^= 1
                image.entries[r.exit.owner-m.BASE] = bytes(changed)
                self.assertIsNone(check(),(r.pc,offset))
                image.entries[r.exit.owner-m.BASE] = old
            image.entries[thunk-m.BASE] = bytes.fromhex('ff2554468a00')
            self.assertIsNone(check())

    def test_canonical_approval_and_no_implicit_prior_rules(self):
        line = self.r.line()
        later = next(r.line() for r in m.RULES if r.pc == 0x89728b)
        for body in (line + line, later + line, line.replace(b'\n', b'\r\n'), line.rstrip(),
                     line.replace(b'semaphore_create', b'mutex_create'), line.replace(b'0xa67558', b'0xa6755c'),
                     line.replace(b'0x89725b', b'0x88e866'), line + b'\n'):
            raw = m.HEADER + body
            with self.assertRaises(ValueError):
                m._selected(raw, sha256(raw).hexdigest())
        with self.assertRaises(ValueError):
            m._selected(m.HEADER+line, sha256(m.HEADER+later).hexdigest())
        self.assertEqual(m._selected(m.HEADER+later, sha256(m.HEADER+later).hexdigest())[0].pc, 0x89728b)


if __name__ == '__main__':
    unittest.main()
