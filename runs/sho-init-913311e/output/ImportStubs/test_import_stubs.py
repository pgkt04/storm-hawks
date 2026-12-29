"""Synthetic controls only. No PE fixture, DLL, decompiler, guest code or host calls."""
import copy
from dataclasses import replace
import json
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))  # only our own recognizer
import import_stubs as g


def fn(entry, end, name='synthetic', *, thunk=False):
    return g.Function(entry, name, thunk, end-entry, ((entry, end),))


def call_row(pc, target):
    return [pc, 5, 'CALL', [
        ['INT_SUB', ['register', 16, 4], [['register', 16, 4], ['const', 4, 4]]],
        ['STORE', None, [['const', 417, 8], ['register', 16, 4], ['const', pc+5, 4]]],
        ['CALL', None, [['ram', target, 4]]]]]


def call_bytes(pc, target):
    return b'\xe8' + ((target-pc-5) & 0xffffffff).to_bytes(4, 'little')


def raw_rows(rows):
    return b''.join(json.dumps(r, separators=(',', ':')).encode('ascii') + b'\n' for r in rows)


class ExactSite(unittest.TestCase):
    def setUp(self):
        self.pc = 0x3002
        self.owner = fn(0x3000, 0x3020)
        self.f = fn(0x2000, 0x2006, 'memcpy', thunk=True)
        self.binding = g.Binding(0x8000, 'MSVCR80.dll', 'memcpy', 'import', 'name', False)
        self.jump = b'\xff\x25\x00\x80\x00\x00'
        self.jrow = [0x2000, 6, 'JMP', [['BRANCHIND', None, [['ram', 0x8000, 4]]]]]
        self.owners = g.Owners([self.owner, self.f])
        self.thunk = self.get_thunk()
        self.assertIsNotNone(self.thunk)
        self.sitespec = dict(pc=self.pc, code=call_bytes(self.pc, self.f.entry), row=call_row(self.pc, self.f.entry),
                             next_row=[self.pc+5, 3, 'ADD', []], thunks={self.f.entry:self.thunk}, owners=self.owners)

    def get_thunk(self, **changes):
        args = dict(f=self.f, binding=self.binding, owners=self.owners, code=self.jump, row=self.jrow)
        return g.thunk_at(**(args | changes))

    def site(self, **changes):
        return g.recognize(**(self.sitespec | changes))[0]

    def test_exact_backward_and_independent_forward_call(self):
        s = self.site()
        self.assertEqual((s.pc, s.owner, s.resume, s.thunk, s.slot, s.name),
                         (0x3002, 0x3000, 0x3007, 0x2000, 0x8000, 'memcpy'))
        # Same valid thunk, independently owned call on the other side of it.
        pc = 0x1010
        owners = g.Owners([self.f, self.owner, fn(0x1000, 0x1020)])
        other = self.site(pc=pc, owners=owners, code=call_bytes(pc, 0x2000), row=call_row(pc, 0x2000),
                          next_row=[pc+5, 1, 'NOP', []])
        self.assertEqual((other.owner, other.resume, other.thunk), (0x1000, 0x1015, 0x2000))
        self.assertIsNone(self.site(pc=self.f.entry, code=self.jump, row=self.jrow))

    def test_exact_memset(self):
        f = replace(self.f, name='memset')
        b = replace(self.binding, name='memset', slot=0x8004)
        owners = g.Owners([f, self.owner])
        t = self.get_thunk(f=f, binding=b, owners=owners, code=b'\xff\x25\x04\x80\0\0',
                           row=[f.entry, 6, 'JMP', [['BRANCHIND', None, [['ram', 0x8004, 4]]]]])
        s = self.site(owners=owners, thunks={f.entry: t})
        self.assertEqual((s.name, s.slot), ('memset', 0x8004))

    def test_indirect_calls_jumps_prefixes_and_interior_targets(self):
        for code in (b'\xff\xd0', b'\xff\x15\0\x80\0\0', b'\xe9'+self.sitespec['code'][1:],
                     b'\x66'+self.sitespec['code'], call_bytes(self.pc, self.f.entry+1),
                     call_bytes(self.pc, self.binding.slot)):
            with self.subTest(code=code):
                self.assertIsNone(self.site(code=code))
        self.assertIsNone(self.site(row=None))
        self.assertIsNone(self.site(pc=0xffffffff))

    def test_entire_call_pcode_not_a_suffix(self):
        base = self.sitespec['row']
        def row_mutate(path, value):
            x = copy.deepcopy(base)
            dst = x
            for key in path[:-1]: dst = dst[key]
            dst[path[-1]] = value
            return x
        changes = [([0], self.pc+1), ([1], 6), ([2], 'CALLIND'), ([3,0,0], 'INT_ADD'),
                   ([3,0,1,1], 20), ([3,0,2,1,1], 8), ([3,1,0], 'LOAD'),
                   ([3,1,2,0,1], 418), ([3,1,2,0,2], 4), ([3,1,2,1,1], 0),
                   ([3,1,2,2,1], self.pc+6), ([3,1,2,2,2], 8), ([3,2,0], 'CALLIND'),
                   ([3,2,2,0,0], 'register'), ([3,2,2,0,1], self.f.entry+1), ([3,2,2,0,2], 2)]
        for path, value in changes:
            with self.subTest(path=path, value=value):
                self.assertIsNone(self.site(row=row_mutate(path, value)))
        for ops in ([['CBRANCH', None, [['const', 2, 4], ['register', 518, 1]]]]+base[3],
                    base[3][1:], [base[3][1],base[3][0],base[3][2]], base[3]+[base[3][2]]):
            self.assertIsNone(self.site(row=base[:3]+[ops]))

    def test_continuation_is_an_exact_listed_start_wholly_in_caller(self):
        for resume in (None, [], [self.pc+4, 6, 'MOV', []], [self.pc+6, 1, 'RET', []],
                       [self.pc+5, 0, 'NOP', []], [self.pc+5, 16, 'MOV', []]):
            self.assertIsNone(self.site(next_row=resume))
        for funcs in ([fn(0x3000, self.pc+5), fn(self.pc+5, 0x3020)],  # cross-owner return
                      [fn(0x3000, self.pc+7)],  # resume starts in owner but extends out
                      [fn(0x3000, self.pc+4)],  # call extends out
                      [self.owner, fn(self.pc+1, self.pc+2)],  # shared interior of caller
                      [self.owner, fn(self.pc+6, self.pc+7)],  # shared interior of resume
                      [], [replace(self.owner, thunk=True)]):
            with self.subTest(owners=funcs):
                self.assertIsNone(self.site(owners=g.Owners([self.f, *funcs])))

    def test_thunk_no_alias_chains_extra_ops_or_indirect_registers(self):
        for code in (b'\xff\xe0', b'\xe9\0\0\0\0', b'\xff\x15'+self.jump[2:], self.jump+b'\x90',
                     b'\xff\x25\x04\x80\0\0', b'\x66'+self.jump):
            self.assertIsNone(self.get_thunk(code=code))
        bran = self.jrow[3][0]
        for ops in ([['BRANCH', None, bran[2]]], [['BRANCHIND', None, [['register', 0, 4]]]],
                    [['BRANCHIND', None, [['ram', 0x8004, 4]]]], [['BRANCHIND', None, [['ram', 0x8000, 2]]]],
                    [['COPY', ['unique', 1, 4], bran[2]], ['BRANCHIND', None, [['unique', 1, 4]]]],
                    [bran, bran]):
            self.assertIsNone(self.get_thunk(row=self.jrow[:3]+[ops]))
        for f in (replace(self.f, name='_memcpy'), replace(self.f, name='memset'), replace(self.f, thunk=False),
                  replace(self.f, size=7), replace(self.f, entry=self.f.entry+1),
                  replace(self.f, ranges=((0x2000,0x2003),(0x2010,0x2013)))):
            self.assertIsNone(self.get_thunk(f=f))
        self.assertIsNone(self.get_thunk(owners=g.Owners([self.f, fn(0x2002, 0x2004)])))

    def test_slot_identity_refuses_decorations_ordinals_aliases_and_delay(self):
        for changes in (dict(module='msvcr80.dll'), dict(module='MSVCR90.dll'), dict(name='memcpy_s'),
                        dict(name='_memcpy'), dict(name='memcpy@12'), dict(name='memmove'), dict(table='delay'),
                        dict(kind='ordinal'), dict(bound=True), dict(slot=0x8002)):
            b = replace(self.binding, **changes)
            self.assertFalse(b.exact())
            self.assertIsNone(self.get_thunk(binding=b))
        for duplicate in (replace(self.binding), replace(self.binding, slot=0x8004),
                          replace(self.binding, name='_memcpy'), replace(self.binding, table='delay')):
            self.assertNotIn('memcpy', g.unique_bindings([self.binding, duplicate]))

    def test_policy_cannot_upgrade_wrong_slot_or_forwarder(self):
        bindings = {'memcpy': self.binding, 'memset': replace(self.binding, slot=0x8004, name='memset')}
        def policy(b):
            return dict(image='sho.exe', iat_va=hex(b.slot), module=b.module, view='disk', table='import',
                        kind='name', name=b.name, selector=b.name, provider='host', disposition='MAPPED', forwarders='')
        a,b = [policy(v) for v in bindings.values()]
        for bad in (dict(iat_va='0x8004'), dict(module='other.dll'), dict(selector='_memcpy'),
                    dict(disposition='DENY'), dict(forwarders='other!memcpy'), dict(table='delay'), dict(view='memory')):
            with self.assertRaises(ValueError):
                g.check_policy([a | bad,b], bindings)
        with self.assertRaises(ValueError):
            g.check_policy([a,b,a], bindings)

    def test_sparse_lookup_uses_width_for_this_store(self):
        raw_call = call_row(self.pc, self.f.entry)
        raw_call[3][1][2][0] = ['space', 'ram', 0]
        first = [self.pc-2, 2, 'MOV', [['LOAD', ['register', 0, 4], [['space','ram',0], ['register',0,4]]]]]
        adjacent = [self.pc+5, 1, 'NOP', []]
        raw = raw_rows([first, raw_call, adjacent])
        self.assertEqual(list(g.candidate_starts(raw, [self.f.entry])), [self.pc])
        self.assertEqual(list(g.candidate_starts(raw, [self.f.entry+1])), [])
        asked = {self.pc-1,self.pc,self.pc+5}
        rows = g.sparse_rows(raw, bytes([3,8]), asked)
        self.assertEqual(set(rows), {self.pc,self.pc+5})
        self.assertIsNotNone(self.site(row=rows[self.pc],next_row=rows[self.pc+5]))
        rows = g.sparse_rows(raw, bytes([8,3]), asked)
        self.assertIsNone(self.site(row=rows[self.pc]))
        with self.assertRaises(ValueError):
            g.sparse_rows(raw, bytes([8]), asked)

    def test_overlapping_records_and_gzip_boundary(self):
        lo = self.f.entry
        before = [lo-3, 4, 'OTHER', []]
        inside = [lo+2, 1, 'OTHER', []]
        for records in ([before,self.jrow], [self.jrow,inside], [self.jrow,self.jrow]):
            self.assertNotIn(lo, g.sparse_rows(raw_rows(records), b'', {lo}))
        # The overlap can originate in the preceding member, even if its last
        # instruction does not itself overlap the desired start.
        left = raw_rows([[0xfff3, 15, 'A', []], [0xfff9, 2, 'B', []]])
        self.assertFalse(g.disjoint(left, 0x10000, 0x10006, len(left), len(left)))
        self.assertTrue(g.disjoint(left, 0x10002, 0x10008, len(left), len(left)))
        right = raw_rows([[0x10000, 5, 'B', []]])
        self.assertFalse(g.disjoint(right, 0xfffc, 0x10001, 0, 0))
        self.assertTrue(g.disjoint(right, 0xfffb, 0x10000, 0, 0))


if __name__ == '__main__':
    unittest.main(verbosity=2)
